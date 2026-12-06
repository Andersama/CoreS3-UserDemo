#include "AppCamera.h"
#if defined(USEKQUIRC)
//#include <k_quirc.h>
#include "k_quirc.h"
#endif

using namespace Page;

AppCamera::AppCamera() : timer(nullptr) {

}

AppCamera::~AppCamera() {
    #if defined(USEKQUIRC)
        k_quirc_destroy(qr);
    #else
        quirc_destroy(qr);
    #endif
    free(buf);
}

void AppCamera::onCustomAttrConfig() {
    LV_LOG_USER(__func__);
}

void AppCamera::onViewLoad() {
    LV_LOG_USER(__func__);
    View.Create(_root);

    Model.LTR553Init();
    Model.CameraInit();

    AttachEvent(_root);
    AttachEvent(View.ui.imgbtn_home, LV_EVENT_CLICKED);
    AttachEvent(View.ui.imgbtn_next, LV_EVENT_CLICKED);
    AttachEvent(View.ui.btn_top_center, LV_EVENT_CLICKED);
    AttachEvent(View.ui.qrcode_next, LV_EVENT_CLICKED);
}

void AppCamera::onViewDidLoad() {
    LV_LOG_USER(__func__);
}

void AppCamera::onViewWillAppear() {
    LV_LOG_USER(__func__);

    timer = lv_timer_create(onTimerUpdate, 30, this);
    stop_capture = false;
}

void AppCamera::onViewDidAppear() {
    LV_LOG_USER(__func__);
}

void AppCamera::onViewWillDisappear() {
    LV_LOG_USER(__func__);
}

void AppCamera::onViewDidDisappear() {
    LV_LOG_USER(__func__);
    lv_timer_del(timer);
}

void AppCamera::onViewUnload() {
    LV_LOG_USER(__func__);

    View.Delete();
    Model.ReleaseFramebuffer();
    Model.CameraDeinit();
}

void AppCamera::onViewDidUnload() {
    LV_LOG_USER(__func__);
}

void AppCamera::AttachEvent(lv_obj_t* obj, lv_event_code_t code) {
    lv_obj_set_user_data(obj, this);
    lv_obj_add_event_cb(obj, onEvent, code, this);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
}

/* https://stackoverflow.com/questions/67869510/c-code-to-covert-16bit-rbg565-to-grayscale-image
 */
uint8_t grayFromRGB565(uint16_t v) {
    /* memory layout of RGB565 in a uint16_t */
    /* ________ ________ GGGBBBBB RRRRRGGG */
    /* Search lgfx::v1::rgb565_2Byte nonswapped */
    /* ________ ________ RRRRRGGG GGGBBBBB */

    /*gggbbbbb*/ /*rrrrrggg*/
    //{ return (((r >> 3) << 3) + (g >> 5)) | (((g >> 2) << 5) | (b >> 3)) << 8;
    //} lgfx::v1::rgb565_2Byte
    /*
        uint32_t r = (v >> 3) & 0x1f;
        uint32_t b = (v >> 8) & 0x1f;
        uint32_t g = (v & 0x7) | ((v >> 10) & 0b00111000);
    */
    uint32_t r5 = (v >> 3) & 0x1f;
    uint32_t g6 = (v & 0x7) << 3 | ((v >> 13) & 0x7);  //(v >> 5) & 0x3f;
    uint32_t b5 = (v >> 8) & 0x1f;
    /*
    uint32_t r5 = (v >> 11) & 0x1f;
    uint32_t g6 = (v >> 5)  & 0x3f;
    uint32_t b5 = v         & 0x1f;
    */
    // Y'601 format
    uint32_t r8 = (r5 << 3);
    uint32_t g8 = (g6 << 2);
    uint32_t b8 = (b5 << 3);

    const uint32_t r_factor = .299 * 0x10000;  // 0x10000;
    const uint32_t g_factor = .587 * 0x10000;  // 0x10000;
    const uint32_t b_factor = .114 * 0x10000;  // 0x10000;
    //
    // uint8_t y = (77u * r8 + 150u * g8 + 29u * b8) >> 8;
    uint8_t y = ((r_factor * r8) + (g_factor * g8) + (b_factor * b8)) >> 16;
    // uint32_t grey = (r * 299 + g * 587 + b * 114);
    // grey /= 500;

    //https://stackoverflow.com/questions/5960247/convert-bitmap-array-to-yuv-ycbcr-nv21
    //uint8_t y = ( (  66 * r8 + 129 * g8 +  25 * b8 + 128) >> 8) +  16;
    return y;
    //(uint16_t)grey;
}

uint16_t gray565FromRGB565(uint16_t v) {
    uint8_t y = grayFromRGB565(v);
    return M5.Display.color565(y, y, y);
}

uint32_t rgb888fromrgb565(uint16_t v) {
    uint32_t r5 = (v >> 11) & 0x1f;
    uint32_t g6 = (v >> 5) & 0x3f;
    uint32_t b5 = v & 0x1f;

    // Y'601 format
    uint32_t r8 = (r5 << 3);
    uint32_t g8 = (g6 << 2);
    uint32_t b8 = (b5 << 3);

    return r8 << 16 | g8 << 8 | b8;
}

void AppCamera::Update() {
    if (Model.GetFramebuffer()) {
        camera_fb_t* fb         = Model.fb;
        int width               = fb->width;
        int height              = fb->height;
        int min_wh              = width < height ? width : height;
        uint32_t y_offset       = (height - min_wh) / 2;
        uint32_t x_offset       = (width - min_wh) / 2;
        const uint32_t target_x = 0;//25;  // 0;
        const uint32_t target_y = 0;//90;  // 68;

        size_t image_pixels = width * height;
        // {scaleX, skewX, transX, skewY, scaleY, transY}
        // float affine[6] = {0.5, 0, 0, 32,  0.5, 0};

        // M5.Display.startWrite();
        // M5.Display.setAddrWindow(0, 32, fb->width, fb->height); //25, 90,
        /*
        M5.Display.pushImageAffine(affine, fb->width, fb->height,
                                        (uint8_t *)Model.fb->buf);
        //M5.Display.writePixels((uint16_t*)Model.fb->buf, image_pixels);
        /*
        M5.Display.pushGrayscaleImageAffine(affine, fb->width, fb->height,
                                                (uint8_t *)Model.fb->buf,
                                                lgfx::v1::rgb565_2Byte,
                                                TFT_WHITE, TFT_BLACK);
                                                */
        /*
        M5.Display.writePixels((uint1_t*)Model.fb->buf, Model.fb->len);
        M5.Display.writePixels((uint16_t*)Model.fb->buf,
                               (int)image_pixels); //int(Model.fb->len / 2)
                               */
        // M5.Display.endWrite();
        //memcpy(,Model.fb->buf,image_pixels*2);

        if (stop_capture) {
            M5.Display.startWrite();
            M5.Display.setAddrWindow(target_x, target_y, fb->width, fb->height);
            M5.Display.writePixels(
                (uint16_t*)Model.fb->buf,
                (int)image_pixels);
            M5.Display.endWrite();

            goto end_frame;
        }

        /* QR Code Reader */
        if (!qr) {
            #if defined(USEKQUIRC)
            qr = k_quirc_new();
            k_quirc_use_otsu(qr,true);
            if (k_quirc_resize(qr, min_wh, min_wh)) {
                if (USBSerial.availableForWrite()) {
                    USBSerial.println("Failed to resize k_quirc");
                }
            } else {
                if (USBSerial.availableForWrite()) {
                    USBSerial.printf("k_quirc initializing with min [w:%d,h:%d]^2",
                                    Model.fb->width, Model.fb->height);
                }
            }
            #else
            qr = quirc_new();
            
            if (quirc_resize(qr, min_wh, min_wh)) {
                USBSerial.println("Failed to resize quirc");
            } else {
                USBSerial.printf("quirc initializing with min [w:%d,h:%d]^2",
                                 Model.fb->width, Model.fb->height);
            }
            #endif 
            if (buf)
                free(buf);
            buf = (uint16_t*)ps_malloc(min_wh*min_wh*2);
        }
        int img_w      = min_wh;
        int img_h      = min_wh;
        #if defined(USEKQUIRC)
        uint8_t* image = k_quirc_begin(qr, &img_w, &img_h);
        #else
        uint8_t* image = quirc_begin(qr, &img_w, &img_h);
        //quirc_set_parameter(qr,lv_slider_get_value(View.ui.k_slider)/1000.0f);
        #endif        
        //niblack threshold is
        //thresh = mean + stddev * static_cast<float>(k);
        if (image) {
            uint8_t* source  = Model.fb->buf;

            /* Grayscale center of image */
            for (uint32_t y = 0; y < min_wh; y++) {
                /*
                for (uint32_t x = 0; x < min_wh; x++) {
                    size_t idx = (y + y_offset) * width + (x + x_offset);
                    // y*min_wh+x
                    uint16_t value = (((uint16_t)source[idx * 2])) +
                                     (((uint16_t)source[idx * 2 + 1]) << 8);
                    image[out_idx++] = grayFromRGB565(value);
                }
                */
                //flip
                for (uint32_t x = 0; x < min_wh; x++) {
                    size_t idx = (y + y_offset) * width + (x + x_offset);
                    size_t out_idx = (y * min_wh) + ((min_wh-1)-x);//(y + y_offset) * width + (x + x_offset);

                    // y*min_wh+x
                    uint16_t value = (((uint16_t)source[idx * 2])) +
                                     (((uint16_t)source[idx * 2 + 1]) << 8);
                    image[out_idx++] = grayFromRGB565(value);
                }
            }
            
            #if defined(USEKQUIRC)
            k_quirc_end(qr, false);
            int num_codes = k_quirc_count(qr);
            uint8_t* qr_image = k_quirc_pixels(qr);
            #else
            quirc_end(qr);
            int num_codes = quirc_count(qr);
            uint8_t* qr_image = quirc_pixels(qr);
            #endif
            
            size_t scanned_pixels = min_wh*min_wh;
            uint16_t region_color = M5.Display.swap565(0,255,255);
            for (size_t y = 0; y < min_wh; y++) {
                uint32_t m_ = min_wh-1;
                uint8_t *row = qr_image + y*min_wh;
                for (size_t x = 0; x < min_wh; x++) {
                    uint8_t p = row[m_ - x];
                    uint8_t l = p == 1 ? 0 : 0xff;
                    buf[y*min_wh+x] = (p > 1) ? region_color : M5.Display.swap565(l,l,l);
                }
            }
            #if 0
            /*
            for (size_t x = 0; x < scanned_pixels; x++) {
                uint8_t p = qr_image[x];
                uint8_t l = p == 1 ? 0 : 0xff;
                buf[x] = (p > 1) ? region_color : M5.Display.swap565(l,l,l);
            }
            */
           
            M5.Display.startWrite();
            M5.Display.setAddrWindow(target_x + x_offset, target_y + y_offset, min_wh, min_wh);
            M5.Display.writePixels(
                (uint16_t*)buf,
                (int)image_pixels);  // int(Model.fb->len / 2)
            M5.Display.endWrite();
            #endif
            #if 1
            M5.Display.startWrite();
            M5.Display.setAddrWindow(target_x, target_y, fb->width, fb->height);
            for (size_t y = 0; y < height; y++) {
                uint32_t left_full_screen_offset = y*width;
                uint32_t right_full_screen_offset = y*width + (x_offset+min_wh);
                uint32_t left_scan_offset = y*min_wh;
                M5.Display.writePixels(
                    (uint16_t*)Model.fb->buf + left_full_screen_offset,
                    (int)x_offset);
                
                M5.Display.writePixels(buf + left_scan_offset, min_wh);

                M5.Display.writePixels(
                    (uint16_t*)Model.fb->buf + right_full_screen_offset,
                    (int)x_offset);
                /*
                M5.Display.writePixels(buf+offset,x_offset);
                M5.Display.writePixels(
                    (uint16_t*)Model.fb->buf + ,
                    (int)image_pixels);
                M5.Display.writePixels(buf+offset,x_offset);
                */
            }
            M5.Display.endWrite();
            #endif
            // USBSerial.printf("QRCodes: %d\n", num_codes);
            M5.Display.setColor(M5.Display.color888(255, 255, 0));
            for (int i = 0; i < num_codes; i++) {
                // M5.Display.setColor(M5.Display.color888(0,255,255));
                #if defined(USEKQUIRC)
                k_quirc_error_t err = k_quirc_decode(qr, i, &qr_result);
                k_quirc_result_t &code = qr_result;
                k_quirc_data_t   &data = qr_result.data;

                auto line_color = err != K_QUIRC_SUCCESS ? M5.Display.color888(255, 255, 0) : M5.Display.color888(0, 255, 0);
                #else
                quirc_extract(qr, i, &code);
                quirc_decode_error_t err = quirc_decode(&code, &data);

                auto line_color = err ? M5.Display.color888(255, 255, 0) : M5.Display.color888(0, 255, 0);
                #endif

                // draw lines around QRCode
                uint32_t m_ = min_wh - 1;
                uint32_t qrcode_tlx = x_offset + target_x;
                uint32_t qrcode_tly = y_offset + target_y;
                if ((qrcode_tly + code.corners[0].y) >= target_y &&
                    (qrcode_tly + code.corners[1].y) >= target_y) {
                    M5.Display.drawWideLine(qrcode_tlx + m_ - code.corners[0].x,
                                            qrcode_tly + code.corners[0].y,
                                            qrcode_tlx + m_ - code.corners[1].x,
                                            qrcode_tly + code.corners[1].y, 3,
                                            line_color);
                }
                if ((qrcode_tly + code.corners[1].y) >= target_y &&
                    (qrcode_tly + code.corners[2].y) >= target_y) {
                    M5.Display.drawWideLine(qrcode_tlx + m_ - code.corners[1].x,
                                            qrcode_tly + code.corners[1].y,
                                            qrcode_tlx + m_ - code.corners[2].x,
                                            qrcode_tly + code.corners[2].y, 3,
                                            line_color);
                }
                if ((qrcode_tly + code.corners[2].y) >= target_y &&
                    (qrcode_tly + code.corners[3].y) >= target_y) {
                    M5.Display.drawWideLine(qrcode_tlx + m_ - code.corners[2].x,
                                            qrcode_tly + code.corners[2].y,
                                            qrcode_tlx + m_ - code.corners[3].x,
                                            qrcode_tly + code.corners[3].y, 3,
                                            line_color);
                }
                if ((qrcode_tly + code.corners[3].y) >= target_y
                    && qrcode_tly + code.corners[0].y >= target_y) {
                    M5.Display.drawWideLine(qrcode_tlx + m_ - code.corners[3].x,
                                            qrcode_tly + code.corners[3].y,
                                            qrcode_tlx + m_ - code.corners[0].x,
                                            qrcode_tly + code.corners[0].y, 3,
                                            line_color);
                }

                #if defined(USEKQUIRC)
                if (err != K_QUIRC_SUCCESS) {
                    if (USBSerial.availableForWrite()) {
                        USBSerial.println(k_quirc_strerror(err));
                    }
                    continue;
                }
                #else
                if (err == QUIRC_ERROR_DATA_ECC) {
                    quirc_flip(&code); //exchanges x,y coordinates, rotates -90*
                    err = quirc_decode(&code, &data);
                }
                if (err) {
                    USBSerial.println(quirc_strerror(err));
                    continue;
                }
                #endif

                M5.Display.setColor(M5.Display.color888(0, 255, 0));
                stop_capture = true;
                lv_event_send(View.ui.qrcode_next, LV_EVENT_CLICKED, NULL);
                // LV_EVENT_READY
                break;
            }
        } else {
            M5.Display.startWrite();
            M5.Display.setAddrWindow(target_x, target_y, fb->width, fb->height);
            M5.Display.writePixels(
                (uint16_t*)Model.fb->buf,
                (int)image_pixels);
            M5.Display.endWrite();

            // M5.Display.color888(255,0,0)
            M5.Display.setColor(M5.Display.color888(255, 0, 0));
            if (USBSerial.availableForWrite()) {
                USBSerial.println("No Image!");
            }
        }
        /*
        // Draw a rectangle*, (don't need this since windowing area makes a border for us anyway*)
        M5.Display.drawRect(x_offset + target_x, y_offset + target_y, min_wh,
                            min_wh);
        M5.Display.drawRect(x_offset + target_x+1, y_offset + target_y + 1, min_wh-2,
                            min_wh-2);
        */
    }
end_frame:
    Model.ReleaseFramebuffer();
}

void AppCamera::onTimerUpdate(lv_timer_t* timer) {
    AppCamera* instance = (AppCamera*)timer->user_data;

    instance->Update();
}

void AppCamera::onEvent(lv_event_t* event) {
    AppCamera* instance = (AppCamera*)lv_event_get_user_data(event);
    LV_ASSERT_NULL(instance);

    lv_obj_t* obj        = lv_event_get_current_target(event);
    lv_event_code_t code = lv_event_get_code(event);

    if (obj == instance->_root) {
        if (code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LEAVE) {
            // instance->_Manager->Pop();
        }
    } else {
        if (code == LV_EVENT_CLICKED) {
            if (obj == instance->View.ui.imgbtn_home) {
                M5.Speaker.playWav(
                    (const uint8_t*)ResourcePool::GetWav("select_0_5s"), ~0u, 1,
                    1);
                instance->_Manager->Replace("Pages/HomeMenu");
            } else if (obj == instance->View.ui.imgbtn_next) {
                USBSerial.print("AppCamera -> AppMic\r\n");
                instance->_Manager->Replace("Pages/AppMic");
            } else if (obj == instance->View.ui.qrcode_next) {
                USBSerial.print("AppCamera -> AppQRCode\r\n");

                #if defined(USEKQUIRC)
                k_quirc_data_t   &data = instance->qr_result.data;
                #else
                quirc_data &data = instance->data;
                #endif
                if (USBSerial.availableForWrite()) {
                    
                    USBSerial.println("Found QRCode!");
                    for (uint32_t p = 0; p < data.payload_len; p++) {
                        uint8_t payload_byte = data.payload[p];
                        USBSerial.print("\\u");
                        USBSerial.print(payload_byte >> 4, HEX);
                        USBSerial.print(payload_byte & 0xf, HEX);
                    }
                    USBSerial.print('\n');
                }
                /* Make audible beep*/
                M5.Speaker.playWav(
                    (const uint8_t*)ResourcePool::GetWav("select_0_5s"), ~0u, 1,
                    1);

                /* copy the payload buffer over */
                PageBase::Stash_t stash;
                #if defined(USEKQUIRC)
                stash.ptr = instance->qr_result.data.payload;
                stash.size = instance->qr_result.data.payload_len;
                #else
                stash.ptr = instance->data.payload;
                stash.size = instance->data.payload_len;
                #endif
                instance->_Manager->Replace("Pages/AppQRCode", &stash);
            }
            else if (obj == instance->View.ui.btn_top_center) {
                k_quirc_use_otsu(instance->qr, !k_quirc_get_use_otsu(instance->qr));
            } 
        }
    }
}
