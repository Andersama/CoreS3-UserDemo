#ifndef __AppQRCode_PRESENTER_H
#define __AppQRCode_PRESENTER_H

#include "AppQRCodeView.h"
#include "AppQRCodeModel.h"
#include "nlohmann/json.hpp"

//#include <Adafruit_MCP3725.h>
#include "arduino_extended_timer.h"
//#include <mp-units/systems/si.h>

namespace Page {
  
class AppQRCode : public PageBase {
   public:
   struct QRCodeResult {
    std::string medication_name;
    double concentration;
    std::string concentration_unit;
    double ml_volume;
    double s_time;
   };

   public:
    AppQRCode();
    virtual ~AppQRCode();

    virtual void onCustomAttrConfig();
    virtual void onViewLoad();
    virtual void onViewDidLoad();
    virtual void onViewWillAppear();
    virtual void onViewDidAppear();
    virtual void onViewWillDisappear();
    virtual void onViewDidDisappear();
    virtual void onViewUnload();
    virtual void onViewDidUnload();

    void onBadMsgpack();
   private:
    void Update();
    void AttachEvent(lv_obj_t* obj) {
        AttachEvent(obj, LV_EVENT_ALL);
    }
    void AttachEvent(lv_obj_t* obj, lv_event_code_t code);
    static void onTimerUpdate(lv_timer_t* timer);
    static void onEvent(lv_event_t* event);

   private:
    AppQRCodeView View;
    AppQRCodeModel Model;
    lv_timer_t* timer;
    std::string update_scratch_buffer;
    std::string update_scratch_buffer1;
};

}  // namespace Page

#endif
