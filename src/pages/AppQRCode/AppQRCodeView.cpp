#include <stdarg.h>
#include <stdio.h>
#include "AppQRCodeView.h"

using namespace Page;

static lv_style_t style_cancel_button;
//static lv_style_t style_prime_button;
static lv_style_t st;
static lv_style_t mt;
#ifdef LV_FONT_MONTSERRAT_8
static lv_style_t mo_8;
#endif
#ifdef LV_FONT_MONTSERRAT_10
static lv_style_t mo_10;
#endif
#ifdef LV_FONT_MONTSERRAT_18
static lv_style_t mo_18;
#endif
#ifdef LV_FONT_MONTSERRAT_20
static lv_style_t mo_20;
#endif
//static lv_style_t lt;


void AppQRCodeView::Create(lv_obj_t* root) {
    lv_style_init(&st);
    lv_style_init(&mt);
    

    //lv_style_init(&lt);
    //auto font_ptr = ResourcePool::GetFont("alibaba_pht_26");
    //lv_font_montserrat_14 lv_font_montserrat_22 lv_font_montserrat_28 lv_font_montserrat_40
    lv_style_set_text_font(&st,&lv_font_montserrat_14);//LV_FONT_MONTSERRAT_34 &lv_font_montserrat_22
    lv_style_set_text_font(&mt,&lv_font_montserrat_22);

    #if LV_FONT_MONTSERRAT_8
    lv_style_init(&mo_8);
    lv_style_set_text_font(&mo_8,&lv_font_montserrat_8);
    #endif
    #if LV_FONT_MONTSERRAT_18
    lv_style_init(&mo_18);
    lv_style_set_text_font(&mo_18,&lv_font_montserrat_18);
    #endif
    #if LV_FONT_MONTSERRAT_10
    lv_style_init(&mo_10);
    lv_style_set_text_font(&mo_10,&lv_font_montserrat_10);
    #endif
    #if LV_FONT_MONTSERRAT_20
    lv_style_init(&mo_20);
    lv_style_set_text_font(&mo_28,&lv_font_montserrat_20);
    #endif
    //lv_style_set_text_font(&lt,&lv_font_montserrat_28);


    /* Copy the top of the camera button app */
    ui.img_bg = lv_img_create(root);
    lv_img_set_src(ui.img_bg, ResourcePool::GetImage("app_qrcode"));

    ui.imgbtn_home = lv_imgbtn_create(root);
    lv_obj_set_size(ui.imgbtn_home, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_imgbtn_set_src(ui.imgbtn_home, LV_IMGBTN_STATE_RELEASED, NULL, ResourcePool::GetImage("qrcode_button_r"), NULL);
    lv_imgbtn_set_src(ui.imgbtn_home, LV_IMGBTN_STATE_PRESSED, NULL, ResourcePool::GetImage("qrcode_button_p"), NULL);
    lv_obj_align(ui.imgbtn_home, LV_ALIGN_TOP_LEFT, 0, 0);
     //;

    ui.imgbtn_next = lv_imgbtn_create(root);
    lv_obj_set_size(ui.imgbtn_next, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_imgbtn_set_src(ui.imgbtn_next, LV_IMGBTN_STATE_RELEASED, NULL, ResourcePool::GetImage("next_r"), NULL);
    lv_imgbtn_set_src(ui.imgbtn_next, LV_IMGBTN_STATE_PRESSED, NULL, ResourcePool::GetImage("next_p"), NULL);
    lv_obj_align(ui.imgbtn_next, LV_ALIGN_TOP_RIGHT, 5, -18);
    lv_obj_add_flag(ui.imgbtn_next, LV_OBJ_FLAG_HIDDEN);

    ui.btn_top_center = lv_btn_create(root);
    lv_obj_remove_style_all(ui.btn_top_center);
    lv_obj_set_size(ui.btn_top_center, 170, 68);
    lv_obj_align(ui.btn_top_center, LV_ALIGN_TOP_MID, 0, -18);
#if 0
    const uint32_t vertical_spacing = 28;
    const uint32_t horizontal_position = 0;
    uint32_t vertical_position = 70;
    /* QR Code Information - Start */
    ui.medication_name = lv_label_create(root);
    //lv_obj_set_size(ui.medication_name, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_width(ui.medication_name, 320);
    lv_label_set_text_static(ui.medication_name, "--- --- ---");
    lv_label_set_long_mode(ui.medication_name, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_style_text_align(ui.medication_name, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(ui.medication_name, LV_ALIGN_TOP_MID, horizontal_position, vertical_position);
    //lv_style_set_text_font()
    static lv_style_t st;
    lv_style_init(&st);
    //auto font_ptr = ResourcePool::GetFont("alibaba_pht_26");
    lv_style_set_text_font(&st,&lv_font_montserrat_22);//LV_FONT_MONTSERRAT_34 &lv_font_montserrat_22
    lv_obj_add_style(ui.medication_name,&st,LV_PART_MAIN);

    vertical_position += vertical_spacing;
    ui.concentration = lv_label_create(root);
    lv_obj_set_width(ui.concentration, 320);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.concentration, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_style_text_align(ui.concentration, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(ui.concentration, LV_ALIGN_TOP_MID, horizontal_position, vertical_position);
#endif
    const uint32_t horizontal_position = 0;
    uint32_t vertical_position = 50;//68;
    uint32_t vertical_spacing  = 40;//28;
    uint32_t text_spacing      = 26;//

    for (uint32_t i = 0; i < ui.component_name.size(); i++) {
        ui.component_name[i] = lv_label_create(root);
        lv_obj_set_width(ui.component_name[i], 320);
        lv_label_set_text_static(ui.component_name[i], "--- Component ---");
        lv_label_set_long_mode(ui.component_name[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(ui.component_name[i], LV_TEXT_ALIGN_LEFT, 0); //LV_TEXT_ALIGN_CENTER
        lv_obj_align(ui.component_name[i], LV_ALIGN_TOP_LEFT, horizontal_position, vertical_position + 40*i); //LV_ALIGN_TOP_MID
        lv_obj_add_style(ui.component_name[i],&mt,LV_PART_MAIN);
        //26 + 14
        //lv_obj_add_style(&lv_font_montserrat_22);
        //lv_style_set_text_font(&st,&lv_font_montserrat_22);//LV_FONT_MONTSERRAT_34 &lv_font_montserrat_22

        ui.component_concentration[i] = lv_label_create(root);
        lv_obj_set_width(ui.component_concentration[i], 80);
        lv_label_set_text_static(ui.component_concentration[i], "?/ml");
        lv_label_set_long_mode(ui.component_concentration[i], LV_LABEL_LONG_SCROLL);
        lv_obj_set_style_text_align(ui.component_concentration[i], LV_TEXT_ALIGN_LEFT, 0); //LV_TEXT_ALIGN_CENTER
        lv_obj_align(ui.component_concentration[i], LV_ALIGN_TOP_LEFT, horizontal_position+240, vertical_position + 40*i); //LV_ALIGN_TOP_MID
        lv_obj_add_style(ui.component_concentration[i],&mo_10,LV_PART_MAIN);
        lv_obj_add_flag(ui.component_concentration[i], LV_OBJ_FLAG_HIDDEN);

        ui.component_amount[i] = lv_label_create(root);
        lv_obj_set_width(ui.component_amount[i], 320);
        lv_label_set_text_static(ui.component_amount[i], "ml");
        lv_label_set_long_mode(ui.component_amount[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(ui.component_amount[i], LV_TEXT_ALIGN_RIGHT, 0); //LV_TEXT_ALIGN_CENTER
        lv_obj_align(ui.component_amount[i], LV_ALIGN_TOP_LEFT, horizontal_position, vertical_position + 40*i + 26); //LV_ALIGN_TOP_MID
        lv_obj_add_style(ui.component_amount[i],&st,LV_PART_MAIN);
    }

    vertical_position = vertical_position + vertical_spacing*2;
    ui.expiry_time = lv_label_create(root);
    lv_obj_set_width(ui.expiry_time, 240);
    lv_label_set_long_mode(ui.expiry_time, LV_LABEL_LONG_WRAP); //LV_LABEL_LONG_SCROLL
    lv_obj_set_style_text_align(ui.expiry_time, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_align(ui.expiry_time, LV_ALIGN_TOP_LEFT, 0, vertical_position);
    lv_obj_add_style(ui.expiry_time, &mo_18, LV_PART_MAIN);
    //lv_obj_add_style(ui.remaining_time,&st,LV_PART_MAIN);

    //vertical_position += vertical_spacing;
    ui.total_time = lv_label_create(root);
    lv_obj_set_width(ui.total_time, 120);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.total_time, LV_LABEL_LONG_SCROLL);
    lv_obj_set_style_text_align(ui.total_time, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(ui.total_time, LV_ALIGN_TOP_MID, horizontal_position, vertical_position+text_spacing*0);
    lv_obj_add_style(ui.total_time, &st, LV_PART_MAIN);
    lv_obj_add_flag(ui.total_time, LV_OBJ_FLAG_HIDDEN);

    /* Full width */
    ui.all_volume = lv_label_create(root);
    lv_obj_set_width(ui.all_volume, 100);
    lv_label_set_text_static(ui.all_volume, "? ml");
    lv_label_set_long_mode(ui.all_volume, LV_LABEL_LONG_SCROLL);
    lv_obj_set_style_text_align(ui.all_volume, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_align(ui.all_volume, LV_ALIGN_TOP_LEFT, horizontal_position+220, vertical_position+text_spacing*0);
    lv_obj_add_style(ui.all_volume,&mo_18,LV_PART_MAIN);
    
    /* Timers */
    ui.running_time = lv_label_create(root);
    lv_obj_set_width(ui.running_time, 120);
    lv_label_set_text_static(ui.running_time, "hh:mm:ss");
    lv_label_set_long_mode(ui.running_time, LV_LABEL_LONG_SCROLL);
    lv_obj_set_style_text_align(ui.running_time, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_align(ui.running_time, LV_ALIGN_TOP_RIGHT, 0, vertical_position+text_spacing*1);
    lv_obj_add_style(ui.running_time, &mt, LV_PART_MAIN);
    lv_obj_add_flag(ui.running_time, LV_OBJ_FLAG_HIDDEN);

    //lv_obj_add_style(ui.running_time,&st,LV_PART_MAIN);
    ui.remaining_time = lv_label_create(root);
    lv_obj_set_width(ui.remaining_time, 120);
    lv_label_set_text_static(ui.remaining_time, "hh:mm:ss");
    lv_label_set_long_mode(ui.remaining_time, LV_LABEL_LONG_SCROLL);
    lv_obj_set_style_text_align(ui.remaining_time, LV_TEXT_ALIGN_CENTER, 0);
    //lv_obj_set_style_text_align(ui.remaining_time, LV_TEXT_ALIGN_LEFT, 0);
    //lv_obj_align(ui.remaining_time, LV_ALIGN_TOP_LEFT, 0, vertical_position+text_spacing*4);
    //lv_obj_align(ui.remaining_time, LV_ALIGN_BOTTOM_LEFT, 0, -28);
    lv_obj_align(ui.remaining_time, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_style(ui.remaining_time, &mt, LV_PART_MAIN);
    
    ui.debug_message = lv_label_create(root);
    lv_obj_set_width(ui.debug_message, 320-lv_obj_get_width(ui.remaining_time));
    lv_obj_align(ui.debug_message, LV_ALIGN_BOTTOM_LEFT, lv_obj_get_width(ui.remaining_time), -34);
    lv_label_set_long_mode(ui.debug_message, LV_LABEL_LONG_SCROLL);
    lv_obj_set_style_text_align(ui.debug_message, LV_TEXT_ALIGN_RIGHT, 0);
    lv_label_set_text_static(ui.debug_message, "");

    /* BOTTOM BUTTONS */
    ui.btn_confirm_start = lv_btn_create(root);
    lv_obj_set_width(ui.btn_confirm_start, 100);
    lv_obj_align(ui.btn_confirm_start, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_set_style_radius(ui.btn_confirm_start, lv_coord_t{}, lv_style_selector_t{});
    lv_obj_set_style_bg_color(ui.btn_confirm_start, lv_color_hex(0x2a9c52), LV_PART_MAIN);
    //lv_obj_set_checkable(ui.btn_confirm_start, true);
    
    ui.btn_confirm_start_label = lv_label_create(ui.btn_confirm_start);
    lv_obj_set_align(ui.btn_confirm_start_label, LV_ALIGN_CENTER);
    lv_label_set_text(ui.btn_confirm_start_label, "Start");

    ui.btn_reject_stop = lv_btn_create(root);
    lv_obj_set_width(ui.btn_reject_stop, 100);
    lv_obj_align(ui.btn_reject_stop, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_set_style_radius(ui.btn_reject_stop, lv_coord_t{}, lv_style_selector_t{});
    lv_style_set_bg_color(&style_cancel_button, lv_color_hex(0xe95a6f)); //0x3b82f6
    lv_obj_add_style(ui.btn_reject_stop, &style_cancel_button, LV_PART_MAIN);
    lv_obj_add_style(ui.btn_reject_stop, &style_cancel_button, LV_STATE_PRESSED);

    ui.btn_reject_stop_label = lv_label_create(ui.btn_reject_stop);
    lv_obj_set_align(ui.btn_reject_stop_label, LV_ALIGN_CENTER);
    lv_label_set_text(ui.btn_reject_stop_label, "Cancel");

    ui.dac_connected_signal = lv_btn_create(ui.btn_confirm_start);
    lv_obj_set_width(ui.dac_connected_signal, 10);
    lv_obj_align(ui.dac_connected_signal, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_set_style_radius(ui.dac_connected_signal, lv_coord_t{}, lv_style_selector_t{});
    lv_obj_set_style_bg_color(ui.dac_connected_signal, lv_color_hex(0xe95a6f), LV_PART_MAIN);
                                                                         //red color 0xe95a6f
    //lv_style_set_bg_color(&style_cancel_button, lv_color_hex(0xe95a6f)); //verimed checkmark green 0x2a9c52
    /*
    ui.btn_prime = lv_btn_create(root);
    lv_obj_set_width(ui.btn_prime, 100);
    lv_obj_align(ui.btn_prime, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_radius(ui.btn_prime, lv_coord_t{}, lv_style_selector_t{});
    lv_style_set_bg_color(&style_cancel_button, lv_color_hex(0x2a9c52)); //verimed checkmark green
    lv_obj_add_style(ui.btn_prime, &style_cancel_button, 0);
    lv_obj_add_style(ui.btn_prime, &style_cancel_button, LV_STATE_PRESSED);

    ui.btn_prime_label = lv_label_create(ui.btn_prime);
    lv_obj_set_align(ui.btn_prime_label, LV_ALIGN_CENTER);
    lv_label_set_text(ui.btn_prime_label, "Prime");
    */

}

void AppQRCodeView::Delete() {
}