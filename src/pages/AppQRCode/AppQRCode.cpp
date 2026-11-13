#include "AppQRCode.h"
//#include <msgpack.hpp>
//#include "msgpack.hpp"
#include <map>
//#include <fmt/format.h>
//#include "fmt/format.h"

using namespace Page;

AppQRCode::AppQRCode() : timer(nullptr) {
}

AppQRCode::~AppQRCode() {
}

void AppQRCode::onCustomAttrConfig() {
    LV_LOG_USER(__func__);
    // SetCustomCacheEnable(true);
    // SetCustomLoadAnimType(PageManager::LOAD_ANIM_OVER_BOTTOM, 1000,
    // lv_anim_path_bounce);
}

void AppQRCode::onViewLoad() {
    LV_LOG_USER(__func__);
    View.Create(_root);

    //lv_label_set_text(View.ui.labelTitle, _Name);
    lv_label_set_text(View.ui.medication_name, "=== ===");
    lv_label_set_text(View.ui.concentration, "Concentration");
    lv_label_set_text(View.ui.volume, "Volume");
    lv_label_set_text(View.ui.total_time, "hh:mm:ss");
    lv_label_set_text(View.ui.remaining_time, "hh:mm:ss");

    AttachEvent(_root);
    AttachEvent(View.ui.imgbtn_home, LV_EVENT_CLICKED);
    AttachEvent(View.ui.imgbtn_next, LV_EVENT_CLICKED);
    AttachEvent(View.ui.btn_top_center, LV_EVENT_CLICKED);

    Model.TickSave = Model.GetData();
}

void AppQRCode::onViewDidLoad() {
    LV_LOG_USER(__func__);
}

void AppQRCode::onViewWillAppear() {
    LV_LOG_USER(__func__);
    Param_t param;
    param.color = lv_color_white();
    param.time  = 1000;

    PAGE_STASH_POP(param);

    lv_obj_set_style_bg_color(_root, param.color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(_root, LV_OPA_COVER, LV_PART_MAIN);
    timer = lv_timer_create(onTimerUpdate, param.time, this);
    //msgpack::object_handle msgpack_handle = msgpack::unpack(priv.Stash.ptr, priv.Stash.size);
    size_t offset = 0;
#if 0
    while(offset < priv.Stash.size) {
        msgpack::object_handle msgpack_handle;
        msgpack::unpack(msgpack_handle, (const char*)priv.Stash.ptr, (size_t)priv.Stash.size, offset);
        msgpack::object msgpack_object = msgpack_handle.get();
        //msgpack::type::tuple<int, bool, std::string> dst;

        size_t item_count = 0;
        
        switch(msgpack_object.type) {
        case msgpack::type::object_type::NIL:
        case msgpack::type::object_type::BOOLEAN:             
        case msgpack::type::object_type::POSITIVE_INTEGER:    
        case msgpack::type::object_type::NEGATIVE_INTEGER:  
        case msgpack::type::object_type::FLOAT32:  
        case msgpack::type::object_type::FLOAT64:              
        case msgpack::type::object_type::STR:                 
        case 6: //msgpack::type::object_type::BIN                 
        case msgpack::type::object_type::ARRAY:               
        case msgpack::type::object_type::MAP:
                             
        case msgpack::type::object_type::EXT:                 
            default:
            break;
        }
        
    }
#endif
    const char* msgpack_ptr = (const char*)priv.Stash.ptr;
    auto msg = nlohmann::json::from_msgpack(msgpack_ptr, msgpack_ptr + priv.Stash.size, true, false);
    
    auto medication         = msg["m"];
    auto concentration      = msg["c"];
    auto concentration_unit = msg["cu"];
    auto volume             = msg["v"];
    auto time               = msg["t"];

    if (medication.is_string() &&
        concentration.is_number_float() &&
        concentration_unit.is_string() &&
        volume.is_number_float() &&
        time.is_number_float()) {
        //std::string medication_name;
        std::string s;
        float f;
        medication.get_to(s);
        lv_label_set_text(View.ui.medication_name, s.c_str());

        concentration.get_to(f);
        concentration_unit.get_to(s);

        lv_label_set_text_fmt(View.ui.concentration, "%f (%s)", f, s.c_str());
        lv_label_set_text_fmt(View.ui.concentration, "Concentration");

        lv_label_set_text_fmt(View.ui.volume, "%f (ml)", f);
        
        time.get_to(f);
        size_t seconds = f;
        size_t minutes = seconds / 60;
        seconds = seconds % 60;
        size_t hours = minutes / 60;
        minutes = minutes % 60;
        s.clear();
        if (hours) {
            if (hours > 9) {
                if (hours > 99) {
                    s.append("+99:");
                } else {
                    s.push_back(char(hours/10) + '0');
                    s.push_back(char(hours%10) + '0');
                    s.push_back(':');
                }
            } else {
                s.append("_");
                s.push_back((char)hours+'0');
                s.append(":");
            }
        }

        lv_label_set_text_fmt(View.ui.total_time, "%02d:%02d:%02d", hours, minutes, seconds);
        lv_label_set_text_fmt(View.ui.remaining_time, "%02d:%02d:%02d", hours, minutes, seconds);
    }
    //msgpack::unpack(priv.Stash.ptr, priv.Stash.size);
    //lv_label_set_text_fmt(View.ui.imgbtn_home, "%s", );
    /*
    lv_label_set_text(View.ui.medication_name, "=== ===");
    lv_label_set_text(View.ui.concentration, "Concentration");
    lv_label_set_text(View.ui.volume, "Volume");
    lv_label_set_text(View.ui.total_time, "hh:mm:ss");
    lv_label_set_text(View.ui.remaining_time, "hh:mm:ss");
    */

    //priv.Stash.ptr;
    //priv.Stash.ptr;
}

void AppQRCode::onViewDidAppear() {
    LV_LOG_USER(__func__);
}

void AppQRCode::onViewWillDisappear() {
    LV_LOG_USER(__func__);
}

void AppQRCode::onViewDidDisappear() {
    LV_LOG_USER(__func__);
    lv_timer_del(timer);
}

void AppQRCode::onViewUnload() {
    LV_LOG_USER(__func__);

    View.Delete();
}

void AppQRCode::onViewDidUnload() {
    LV_LOG_USER(__func__);
}

void AppQRCode::AttachEvent(lv_obj_t* obj, lv_event_code_t code) {
    lv_obj_set_user_data(obj, this);
    lv_obj_add_event_cb(obj, onEvent, code, this);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
}

void AppQRCode::Update() {
    /*
    lv_label_set_text_fmt(View.ui.labelTick, "tick = %d save = %d",
                          Model.GetData(), Model.TickSave);
                          */
    //data->payload, data->payload_len
    /* Per frame update? */
    //lv_label_set_text_fmt(View.ui.medication_name, "%s", );
}

void AppQRCode::onTimerUpdate(lv_timer_t* timer) {
    AppQRCode* instance = (AppQRCode*)timer->user_data;

    instance->Update();
}

void AppQRCode::onEvent(lv_event_t* event) {
    AppQRCode* instance = (AppQRCode*)lv_event_get_user_data(event);
    LV_ASSERT_NULL(instance);

    lv_obj_t* obj        = lv_event_get_current_target(event);
    lv_event_code_t code = lv_event_get_code(event);

    if (obj == instance->_root) {
        if (code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LEAVE) {
            // instance->_Manager->Pop();
            if (obj == instance->View.ui.imgbtn_home) {
                M5.Speaker.playWav(
                    (const uint8_t*)ResourcePool::GetWav("select_0_5s"), ~0u, 1,
                    1);
                instance->_Manager->Replace("Pages/HomeMenu");
            } else if (obj == instance->View.ui.imgbtn_next) {
                USBSerial.print("AppCamera -> QRCode\r\n");
                instance->_Manager->Replace("Pages/AppQRCode");
            }
        }
    }
}
