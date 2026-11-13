#include <stdarg.h>
#include <stdio.h>
#include "AppQRCodeView.h"

using namespace Page;

void AppQRCodeView::Create(lv_obj_t* root) {
    /* Copy the top of the camera button app */
    ui.img_bg = lv_img_create(root);
    lv_img_set_src(ui.img_bg, ResourcePool::GetImage("app_camera"));

    ui.imgbtn_home = lv_imgbtn_create(root);
    lv_obj_set_size(ui.imgbtn_home, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_imgbtn_set_src(ui.imgbtn_home, LV_IMGBTN_STATE_RELEASED, NULL, ResourcePool::GetImage("home_r"), NULL);
    lv_imgbtn_set_src(ui.imgbtn_home, LV_IMGBTN_STATE_PRESSED, NULL, ResourcePool::GetImage("home_p"), NULL);
    lv_obj_align(ui.imgbtn_home, LV_ALIGN_TOP_LEFT, 0, 0);

    ui.imgbtn_next = lv_imgbtn_create(root);
    lv_obj_set_size(ui.imgbtn_next, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_imgbtn_set_src(ui.imgbtn_next, LV_IMGBTN_STATE_RELEASED, NULL, ResourcePool::GetImage("next_r"), NULL);
    lv_imgbtn_set_src(ui.imgbtn_next, LV_IMGBTN_STATE_PRESSED, NULL, ResourcePool::GetImage("next_p"), NULL);
    lv_obj_align(ui.imgbtn_next, LV_ALIGN_TOP_RIGHT, 5, 0);

    ui.btn_top_center = lv_btn_create(root);
    lv_obj_remove_style_all(ui.btn_top_center);
    lv_obj_set_size(ui.btn_top_center, 170, 68);
    lv_obj_align(ui.btn_top_center, LV_ALIGN_TOP_MID, 0, 0);

    /* QR Code Information - Start */
    ui.medication_name = lv_label_create(root);
    //lv_obj_set_size(ui.medication_name, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_width(ui.medication_name, 400);
    lv_label_set_text_static(ui.medication_name, "--- --- ---");
    lv_label_set_long_mode(ui.medication_name, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_align(ui.medication_name, LV_ALIGN_TOP_MID, 0, 20);

    ui.concentration = lv_label_create(root);
    lv_obj_set_width(ui.concentration, 400);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.concentration, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_align(ui.concentration, LV_ALIGN_TOP_MID, 0, 40);
    

    ui.volume = lv_label_create(root);
    lv_obj_set_width(ui.volume, 400);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.volume, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_align(ui.volume, LV_ALIGN_TOP_MID, 0, 60);

    ui.total_time = lv_label_create(root);
    lv_obj_set_width(ui.total_time, 195);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.total_time, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_align(ui.total_time, LV_ALIGN_TOP_LEFT, 5, 80);

    ui.remaining_time = lv_label_create(root);
    lv_obj_set_width(ui.remaining_time, 195);
    //lv_label_set_text_static(ui.medication_name, "");
    lv_label_set_long_mode(ui.remaining_time, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_align(ui.remaining_time, LV_ALIGN_TOP_RIGHT, 5, 80);
}

void AppQRCodeView::Delete() {
}