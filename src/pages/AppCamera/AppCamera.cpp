#include "AppCamera.h"

using namespace Page;

AppCamera::AppCamera() : timer(nullptr) {
    // code = (struct quirc_code *)ps_malloc(sizeof(struct quirc_code));
    // data = (struct quirc_data *)ps_malloc(sizeof(struct quirc_data));
}

AppCamera::~AppCamera() {
    quirc_destroy(qr);
    if (img_buffer) free(img_buffer);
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

    const uint32_t r_factor = .299 * 0x100;  // 0x10000;
    const uint32_t g_factor = .587 * 0x100;  // 0x10000;
    const uint32_t b_factor = .114 * 0x100;  // 0x10000;
    //
    // uint8_t y = (77u * r8 + 150u * g8 + 29u * b8) >> 8;
    uint8_t y = ((r_factor * r8) + (g_factor * g8) + (b_factor * b8)) >> 8;
    // uint32_t grey = (r * 299 + g * 587 + b * 114);
    // grey /= 500;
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

uint32_t extract_center_gray_square_regionRGB565(uint8_t* image, uint32_t w,
                                                 uint32_t h, uint8_t* source) {
    uint64_t min_wh   = w < h ? w : h;
    uint64_t pixels   = w * h;
    uint32_t y_offset = (h - min_wh) / 2;
    uint32_t x_offset = (w - min_wh) / 2;
    uint32_t out_idx  = 0;
    for (uint32_t y = 0; y < min_wh; y++) {
        for (uint32_t x = 0; x < min_wh; x++) {
            size_t idx = (y + y_offset) * w + (x + x_offset);
            // y*min_wh+x
            image[out_idx++] =
                grayFromRGB565(((uint16_t)source[idx * 2])
                               << 8 + (uint16_t)source[idx * 2 + 1]);
        }
    }
    /*
    for (size_t i = 0; i < image_pixels; i++) {
        image[i] = grayFromRGB565(((uint16_t)source[i*2])<<8 +
    (uint16_t)source[i*2+1]);
    }
    */
    return out_idx;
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
        const uint32_t target_y = 68;//90;  // 68;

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

        /* QR Code Reader */
        if (!qr) {
            qr = quirc_new();
            if (quirc_resize(qr, min_wh, min_wh)) {
                USBSerial.println("Failed to resize quirc");
            } else {
                USBSerial.printf("quirc initializing with min [w:%d,h:%d]^2",
                                 Model.fb->width, Model.fb->height);
            }
            //img_buffer = (uint16_t*)calloc(2, image_pixels);
        }
        int img_w      = min_wh;
        int img_h      = min_wh;
        uint8_t* image = quirc_begin(qr, &img_w, &img_h);
        if (image) {
            /*
            // {scaleX, skewX, transX, skewY, scaleY, transY}
            float affine[6] = {0.25, 0, 0, 0,  0.25, 0};
            M5.Display.pushGrayscaleImageAffine(affine, fb->width, fb->height,
                                                    (uint8_t *)Model.fb->buf,
                                                    lgfx::v1::grayscale_8bit,
                                                    TFT_WHITE, TFT_BLACK);

            //auto pc = lgfx::v1::LGFXBase::create_pc_gray(image,
            lgfx::v1::grayscale_8bit, lgfx::v1::convert_to_rgb888(TFT_WHITE),
            lgfx::v1::convert_to_rgb888(TFT_BLACK));
            //CoreS3.Display.pushGrayscaleImageAffine();
            //M5.Display.pushGrayscaleImageAffine(image,
            lgfx::v1::grayscale_8bit);
            */
            // memcpy(image, Model.fb->buf, Model.fb->len);

            // extract_center_gray_square_regionRGB565(image, width, height,
            // (uint16_t*)Model.fb->buf);
            /*
            for (size_t i = 0; i < image_pixels; i++) {
                image[i] = grayFromRGB565(((uint16_t)Model.fb->buf[i*2])<<8 +
            (uint16_t)Model.fb->buf[i*2+1]);
            }
            */

            uint8_t* source  = Model.fb->buf;
            uint64_t out_idx = 0;
            for (uint32_t y = 0; y < min_wh; y++) {
                for (uint32_t x = 0; x < min_wh; x++) {
                    size_t idx = (y + y_offset) * width + (x + x_offset);
                    // y*min_wh+x
                    uint16_t value = (((uint16_t)source[idx * 2])) +
                                     (((uint16_t)source[idx * 2 + 1]) << 8);
                    // M5.Display.getColorConverter()
                    // M5.Display.color565();
                    image[out_idx++] = grayFromRGB565(value);
                }
            }

            M5.Display.startWrite();
            M5.Display.setAddrWindow(target_x, target_y, fb->width, fb->height);
#if 0
            for (uint32_t b = 0; b < image_pixels; b++) {
                //uint8_t y = image[b];
                //uint32_t rgb888 = rgb888fromrgb565((((uint16_t)Model.fb->buf[b*2]) << 8) + (((uint16_t)Model.fb->buf[b*2+1]) ));
                //uint32_t rgb888 = M5.Display.color888(0x3,0x7,0xf); //b,r,g ???? r->b, g->r b->g
                //img_buffer[b] = M5.Display.swap565(255,0,0);
                    //M5.Display.color24to16(rgb888);
                //gray565FromRGB565((((uint16_t)Model.fb->buf[b*2]) << 8) + (((uint16_t)Model.fb->buf[b*2+1]) ));//M5.Display.color565(y,y,y);
                uint16_t value = (((uint16_t)source[b*2])) + (((uint16_t)source[b*2+1]) << 8);
                uint8_t y = grayFromRGB565(value);
                img_buffer[b] = M5.Display.swap565(y,y,y);
            }
#endif
            /*
            for (uint32_t y = 0; y < fb->height; y++) {
                for (uint32_t x = 0; x < fb->width; x++) {
                    uint8_t y = image[out_idx];
                    img_buffer[out_idx++] = M5.Display.color565(y,y,y);
                }
            }
            */
            // M5.Display.writePixels((uint16_t*)image,(int)fb->width);
            // M5.Display.writePixels(img_buffer,(int)image_pixels);
            M5.Display.writePixels(
                (uint16_t*)Model.fb->buf,
                (int)image_pixels);  // int(Model.fb->len / 2)
            M5.Display.endWrite();

            quirc_end(qr);

            int num_codes = quirc_count(qr);
            // USBSerial.printf("QRCodes: %d\n", num_codes);
            M5.Display.setColor(M5.Display.color888(255, 255, 0));
            for (int i = 0; i < num_codes; i++) {
                // M5.Display.setColor(M5.Display.color888(0,255,255));
                quirc_extract(qr, i, &code);
                quirc_decode_error_t err = quirc_decode(&code, &data);
                if (err == QUIRC_ERROR_DATA_ECC) {
                    quirc_flip(&code); //exchanges x,y coordinates, rotates -90*
                    err = quirc_decode(&code, &data);
                }
                if (err) {
                    USBSerial.println(quirc_strerror(err));
                    continue;
                }

                // draw lines around QRCode
                uint32_t qrcode_tlx = x_offset + target_x;
                uint32_t qrcode_tly = y_offset + target_y;
                M5.Display.drawWideLine(qrcode_tlx + code.corners[0].x,
                                        qrcode_tly + code.corners[0].y,
                                        qrcode_tlx + code.corners[1].x,
                                        qrcode_tly + code.corners[1].y, 3,
                                        M5.Display.color888(0, 255, 0));
                M5.Display.drawWideLine(qrcode_tlx + code.corners[1].x,
                                        qrcode_tly + code.corners[1].y,
                                        qrcode_tlx + code.corners[2].x,
                                        qrcode_tly + code.corners[2].y, 3,
                                        M5.Display.color888(0, 255, 0));
                M5.Display.drawWideLine(qrcode_tlx + code.corners[2].x,
                                        qrcode_tly + code.corners[2].y,
                                        qrcode_tlx + code.corners[3].x,
                                        qrcode_tly + code.corners[3].y, 3,
                                        M5.Display.color888(0, 255, 0));
                M5.Display.drawWideLine(qrcode_tlx + code.corners[3].x,
                                        qrcode_tly + code.corners[3].y,
                                        qrcode_tlx + code.corners[0].x,
                                        qrcode_tly + code.corners[0].y, 3,
                                        M5.Display.color888(0, 255, 0));

                M5.Display.setColor(M5.Display.color888(0, 255, 0));
                USBSerial.println("Found QRCode!");
                for (uint32_t p = 0; p < data.payload_len; p++) {
                    uint8_t payload_byte = data.payload[p];
                    USBSerial.print("\\u");
                    USBSerial.print(payload_byte >> 4, HEX);
                    USBSerial.print(payload_byte & 0xf, HEX);
                }
                USBSerial.print('\n');
                lv_event_send(View.ui.qrcode_next, LV_EVENT_CLICKED, NULL);
                // LV_EVENT_READY
                break;
            }
        } else {
            // M5.Display.color888(255,0,0)
            M5.Display.setColor(M5.Display.color888(255, 0, 0));
            USBSerial.println("No Image!");
        }
        M5.Display.drawRect(x_offset + target_x, y_offset + target_y, min_wh,
                            min_wh);
    }
    Model.ReleaseFramebuffer();

    /*
    uint32_t als_ch0 = Model.GetLTR553AlsCh0Value();
    uint32_t als_ch1 = Model.GetLTR553AlsCh1Value();
    uint16_t ps      = Model.GetLTR553PsValue();

    // USBSerial.printf("als ch0: %d, als ch1: %d, ps: %d\r\n", als_ch0,
    // als_ch1, ps);
    
    uint8_t als_num = map(als_ch0, 0, 0x50, 0, 9);
    uint8_t ps_num  = map(ps, 0, 0x800, 0, 9);

    // USBSerial.printf("als num: %d, ps num: %d\r\n", als_num, ps_num);
    for (size_t i = 0; i < 8; i++) {
        lv_obj_add_flag(View.ui.obj_ltr553_als_list[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(View.ui.obj_ltr553_ps_list[i], LV_OBJ_FLAG_HIDDEN);
    }

    for (size_t i = 0; i < (als_num > 8 ? 8 : als_num); i++) {
        lv_obj_clear_flag(View.ui.obj_ltr553_als_list[i], LV_OBJ_FLAG_HIDDEN);
    }

    for (size_t i = 0; i < (ps_num > 8 ? 8 : ps_num); i++) {
        lv_obj_clear_flag(View.ui.obj_ltr553_ps_list[i], LV_OBJ_FLAG_HIDDEN);
    }
    */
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
                /* Make audible beep*/
                M5.Speaker.playWav(
                    (const uint8_t*)ResourcePool::GetWav("select_0_5s"), ~0u, 1,
                    1);

                /* copy the payload buffer over */
                PageBase::Stash_t stash;
                stash.ptr = instance->data.payload;
                stash.size = instance->data.payload_len;

                instance->_Manager->Replace("Pages/AppQRCode", &stash);
            }
        }
    }
}
