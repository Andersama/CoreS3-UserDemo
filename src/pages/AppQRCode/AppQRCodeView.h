#ifndef __AppQRCode_VIEW_H
#define __AppQRCode_VIEW_H

#include "../Page.h"
#include <array>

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

        /*
        lv_obj_t* medication_name;
        lv_obj_t* concentration;
        lv_obj_t* volume;
        */
        /* Medication Overview Information */
        std::array<lv_obj_t*,2> component_name;
        std::array<lv_obj_t*,2> component_concentration;
        std::array<lv_obj_t*,2> component_amount;
        lv_obj_t* all_volume;
        // Date / Time format MM/DD/YYYY HH:MM
        lv_obj_t* expiry_time;
        lv_obj_t* total_time;
        /* Pump Information */
        lv_obj_t* running_time;
        lv_obj_t* remaining_time;

        /* Buttons */
        lv_obj_t* btn_confirm_start;
        lv_obj_t* btn_confirm_start_label;

        lv_obj_t* btn_prime;
        lv_obj_t* btn_prime_label;

        lv_obj_t* btn_reject_stop;
        lv_obj_t* btn_reject_stop_label;
        /* Flashy Lights */
        lv_obj_t* dac_connected_signal;

        lv_obj_t* debug_message;
    } ui;

   private:
};

}  // namespace Page

#endif  // !__VIEW_H
