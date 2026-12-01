#ifndef __AppQRCode_VIEW_H
#define __AppQRCode_VIEW_H

#include "../Page.h"

namespace Page {

class AppQRCodeView {
   public:
    void Create(lv_obj_t* root);
    void Delete();

   public:
    struct {
        lv_obj_t* img_bg;
        lv_obj_t* imgbtn_home;
        lv_obj_t* imgbtn_next;
        
        lv_obj_t* btn_top_center;

        lv_obj_t* medication_name;
        lv_obj_t* concentration;
        lv_obj_t* volume;
        lv_obj_t* total_time;

        lv_obj_t* running_time;
        lv_obj_t* remaining_time;

        lv_obj_t* btn_confirm_start;
        lv_obj_t* btn_confirm_start_label;

        lv_obj_t* btn_prime;
        lv_obj_t* btn_prime_label;

        lv_obj_t* btn_reject_stop;
        lv_obj_t* btn_reject_stop_label;

        lv_obj_t* debug_message;
    } ui;

   private:
};

}  // namespace Page

#endif  // !__VIEW_H
