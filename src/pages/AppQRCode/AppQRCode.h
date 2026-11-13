#ifndef __AppQRCode_PRESENTER_H
#define __AppQRCode_PRESENTER_H

#include "AppQRCodeView.h"
#include "AppQRCodeModel.h"
#include <quirc.h>
#include "nlohmann/json.hpp"

namespace Page {

class AppQRCode : public PageBase {
   public:
    typedef struct {
        uint16_t time;
        lv_color_t color;
    } Param_t;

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

    quirc_code *code = nullptr;
    quirc_data *data = nullptr;
    quirc      *qr = nullptr;
};

}  // namespace Page

#endif
