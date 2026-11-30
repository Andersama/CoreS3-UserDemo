#ifndef __APPCAMERA_PRESENTER_H
#define __APPCAMERA_PRESENTER_H

#include "AppCameraView.h"
#include "AppCameraModel.h"

#if defined(USEKQUIRC)
//#include <k_quirc.h>
#include "k_quirc.h"
#else
#include <quirc.h>
#endif

namespace Page {

class AppCamera : public PageBase {
   public:
    AppCamera();
    virtual ~AppCamera();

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
    AppCameraView View;
    AppCameraModel Model;
    lv_timer_t* timer;
#if defined(USEKQUIRC)
    k_quirc *qr = nullptr;
    k_quirc_result_t qr_result;
    uint16_t   *buf = nullptr;
#else
    quirc_code code;
    quirc_data data;
    quirc      *qr = nullptr;
    uint16_t   *buf = nullptr;
#endif
    bool stop_capture = false;
};

}  // namespace Page

#endif
