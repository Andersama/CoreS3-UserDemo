#include "AppQRCode.h"
// #include <msgpack.hpp>
// #include "msgpack.hpp"
#include <map>
// #include <fmt/format.h>
// #include "fmt/format.h"
#include "pump_voltage_control.h"
//#include "Adafruit_MCP4725.h"
//Adafruit_MCP4725 dac;

using namespace Page;

struct infusion {
    extended_timer timer;
    qvpump::infusion_plan plan;
    std::string medication;
    std::string concentration_unit;
    float concentration;
    uint32_t remaining_time_milliseconds;
    uint32_t total_time_milliseconds;
    uint32_t status_flag;
};

infusion current_infusion;
infusion next_infusion;

std::array<qvpump::infusion_rate, 4096> device_rate_array = {
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{0 / 1000.0, 60},
    qvpump::infusion_rate{4.6363463 / 1000.0, 60},
    qvpump::infusion_rate{4.6406207 / 1000.0, 60},
    qvpump::infusion_rate{4.6448946 / 1000.0, 60},
    qvpump::infusion_rate{4.649169 / 1000.0, 60},
    qvpump::infusion_rate{4.653443 / 1000.0, 60},
    qvpump::infusion_rate{4.6576805 / 1000.0, 60},
    qvpump::infusion_rate{4.661868 / 1000.0, 60},
    qvpump::infusion_rate{4.6660557 / 1000.0, 60},
    qvpump::infusion_rate{4.670243 / 1000.0, 60},
    qvpump::infusion_rate{4.6744304 / 1000.0, 60},
    qvpump::infusion_rate{4.678618 / 1000.0, 60},
    qvpump::infusion_rate{4.6828055 / 1000.0, 60},
    qvpump::infusion_rate{4.686993 / 1000.0, 60},
    qvpump::infusion_rate{4.6911807 / 1000.0, 60},
    qvpump::infusion_rate{4.6953683 / 1000.0, 60},
    qvpump::infusion_rate{4.699556 / 1000.0, 60},
    qvpump::infusion_rate{4.703743 / 1000.0, 60},
    qvpump::infusion_rate{4.7079306 / 1000.0, 60},
    qvpump::infusion_rate{4.712118 / 1000.0, 60},
    qvpump::infusion_rate{4.7163057 / 1000.0, 60},
    qvpump::infusion_rate{4.7204933 / 1000.0, 60},
    qvpump::infusion_rate{4.724681 / 1000.0, 60},
    qvpump::infusion_rate{4.7288685 / 1000.0, 60},
    qvpump::infusion_rate{4.7330556 / 1000.0, 60},
    qvpump::infusion_rate{4.737243 / 1000.0, 60},
    qvpump::infusion_rate{4.7414308 / 1000.0, 60},
    qvpump::infusion_rate{4.745618 / 1000.0, 60},
    qvpump::infusion_rate{4.7498055 / 1000.0, 60},
    qvpump::infusion_rate{4.753993 / 1000.0, 60},
    qvpump::infusion_rate{4.7581806 / 1000.0, 60},
    qvpump::infusion_rate{4.762368 / 1000.0, 60},
    qvpump::infusion_rate{4.766556 / 1000.0, 60},
    qvpump::infusion_rate{4.7707434 / 1000.0, 60},
    qvpump::infusion_rate{4.774931 / 1000.0, 60},
    qvpump::infusion_rate{4.779118 / 1000.0, 60},
    qvpump::infusion_rate{4.7833056 / 1000.0, 60},
    qvpump::infusion_rate{4.787493 / 1000.0, 60},
    qvpump::infusion_rate{4.791681 / 1000.0, 60},
    qvpump::infusion_rate{4.7958684 / 1000.0, 60},
    qvpump::infusion_rate{4.800056 / 1000.0, 60},
    qvpump::infusion_rate{4.804243 / 1000.0, 60},
    qvpump::infusion_rate{4.8084307 / 1000.0, 60},
    qvpump::infusion_rate{4.8126183 / 1000.0, 60},
    qvpump::infusion_rate{4.816806 / 1000.0, 60},
    qvpump::infusion_rate{4.8209934 / 1000.0, 60},
    qvpump::infusion_rate{4.8252263 / 1000.0, 60},
    qvpump::infusion_rate{4.8294716 / 1000.0, 60},
    qvpump::infusion_rate{4.833717 / 1000.0, 60},
    qvpump::infusion_rate{4.837962 / 1000.0, 60},
    qvpump::infusion_rate{4.8422074 / 1000.0, 60},
    qvpump::infusion_rate{4.8464527 / 1000.0, 60},
    qvpump::infusion_rate{4.850698 / 1000.0, 60},
    qvpump::infusion_rate{4.8549433 / 1000.0, 60},
    qvpump::infusion_rate{4.8591886 / 1000.0, 60},
    qvpump::infusion_rate{4.863434 / 1000.0, 60},
    qvpump::infusion_rate{4.867679 / 1000.0, 60},
    qvpump::infusion_rate{4.8719244 / 1000.0, 60},
    qvpump::infusion_rate{4.876169 / 1000.0, 60},
    qvpump::infusion_rate{4.880415 / 1000.0, 60},
    qvpump::infusion_rate{4.8846602 / 1000.0, 60},
    qvpump::infusion_rate{4.8889055 / 1000.0, 60},
    qvpump::infusion_rate{4.8931503 / 1000.0, 60},
    qvpump::infusion_rate{4.897396 / 1000.0, 60},
    qvpump::infusion_rate{4.9016414 / 1000.0, 60},
    qvpump::infusion_rate{4.905886 / 1000.0, 60},
    qvpump::infusion_rate{4.9101315 / 1000.0, 60},
    qvpump::infusion_rate{4.914377 / 1000.0, 60},
    qvpump::infusion_rate{4.918622 / 1000.0, 60},
    qvpump::infusion_rate{4.9228673 / 1000.0, 60},
    qvpump::infusion_rate{4.9271126 / 1000.0, 60},
    qvpump::infusion_rate{4.931358 / 1000.0, 60},
    qvpump::infusion_rate{4.935603 / 1000.0, 60},
    qvpump::infusion_rate{4.9398484 / 1000.0, 60},
    qvpump::infusion_rate{4.9440937 / 1000.0, 60},
    qvpump::infusion_rate{4.948339 / 1000.0, 60},
    qvpump::infusion_rate{4.9525843 / 1000.0, 60},
    qvpump::infusion_rate{4.9568295 / 1000.0, 60},
    qvpump::infusion_rate{4.961075 / 1000.0, 60},
    qvpump::infusion_rate{4.9653206 / 1000.0, 60},
    qvpump::infusion_rate{4.9695654 / 1000.0, 60},
    qvpump::infusion_rate{4.9738107 / 1000.0, 60},
    qvpump::infusion_rate{4.978056 / 1000.0, 60},
    qvpump::infusion_rate{4.982301 / 1000.0, 60},
    qvpump::infusion_rate{4.9865465 / 1000.0, 60},
    qvpump::infusion_rate{4.990792 / 1000.0, 60},
    qvpump::infusion_rate{4.995037 / 1000.0, 60},
    qvpump::infusion_rate{4.999282 / 1000.0, 60},
    qvpump::infusion_rate{5.0035276 / 1000.0, 60},
    qvpump::infusion_rate{5.007773 / 1000.0, 60},
    qvpump::infusion_rate{5.0120177 / 1000.0, 60},
    qvpump::infusion_rate{5.0162635 / 1000.0, 60},
    qvpump::infusion_rate{5.0205083 / 1000.0, 60},
    qvpump::infusion_rate{5.0247536 / 1000.0, 60},
    qvpump::infusion_rate{5.0289993 / 1000.0, 60},
    qvpump::infusion_rate{5.033244 / 1000.0, 60},
    qvpump::infusion_rate{5.03749 / 1000.0, 60},
    qvpump::infusion_rate{5.0417347 / 1000.0, 60},
    qvpump::infusion_rate{5.04598 / 1000.0, 60},
    qvpump::infusion_rate{5.0502257 / 1000.0, 60},
    qvpump::infusion_rate{5.0544705 / 1000.0, 60},
    qvpump::infusion_rate{5.058716 / 1000.0, 60},
    qvpump::infusion_rate{5.0629606 / 1000.0, 60},
    qvpump::infusion_rate{5.0672064 / 1000.0, 60},
    qvpump::infusion_rate{5.0714517 / 1000.0, 60},
    qvpump::infusion_rate{5.075697 / 1000.0, 60},
    qvpump::infusion_rate{5.079942 / 1000.0, 60},
    qvpump::infusion_rate{5.084187 / 1000.0, 60},
    qvpump::infusion_rate{5.088433 / 1000.0, 60},
    qvpump::infusion_rate{5.092678 / 1000.0, 60},
    qvpump::infusion_rate{5.096923 / 1000.0, 60},
    qvpump::infusion_rate{5.1011686 / 1000.0, 60},
    qvpump::infusion_rate{5.1054134 / 1000.0, 60},
    qvpump::infusion_rate{5.109659 / 1000.0, 60},
    qvpump::infusion_rate{5.1139045 / 1000.0, 60},
    qvpump::infusion_rate{5.1181493 / 1000.0, 60},
    qvpump::infusion_rate{5.122395 / 1000.0, 60},
    qvpump::infusion_rate{5.12664 / 1000.0, 60},
    qvpump::infusion_rate{5.130885 / 1000.0, 60},
    qvpump::infusion_rate{5.135131 / 1000.0, 60},
    qvpump::infusion_rate{5.1398044 / 1000.0, 60},
    qvpump::infusion_rate{5.1444907 / 1000.0, 60},
    qvpump::infusion_rate{5.1491766 / 1000.0, 60},
    qvpump::infusion_rate{5.1538634 / 1000.0, 60},
    qvpump::infusion_rate{5.15855 / 1000.0, 60},
    qvpump::infusion_rate{5.1632195 / 1000.0, 60},
    qvpump::infusion_rate{5.167874 / 1000.0, 60},
    qvpump::infusion_rate{5.1725283 / 1000.0, 60},
    qvpump::infusion_rate{5.177183 / 1000.0, 60},
    qvpump::infusion_rate{5.181837 / 1000.0, 60},
    qvpump::infusion_rate{5.1864915 / 1000.0, 60},
    qvpump::infusion_rate{5.191146 / 1000.0, 60},
    qvpump::infusion_rate{5.195801 / 1000.0, 60},
    qvpump::infusion_rate{5.2004547 / 1000.0, 60},
    qvpump::infusion_rate{5.205109 / 1000.0, 60},
    qvpump::infusion_rate{5.209764 / 1000.0, 60},
    qvpump::infusion_rate{5.2144184 / 1000.0, 60},
    qvpump::infusion_rate{5.2190723 / 1000.0, 60},
    qvpump::infusion_rate{5.223727 / 1000.0, 60},
    qvpump::infusion_rate{5.2283816 / 1000.0, 60},
    qvpump::infusion_rate{5.233036 / 1000.0, 60},
    qvpump::infusion_rate{5.23769 / 1000.0, 60},
    qvpump::infusion_rate{5.242345 / 1000.0, 60},
    qvpump::infusion_rate{5.2469993 / 1000.0, 60},
    qvpump::infusion_rate{5.251653 / 1000.0, 60},
    qvpump::infusion_rate{5.256308 / 1000.0, 60},
    qvpump::infusion_rate{5.2609625 / 1000.0, 60},
    qvpump::infusion_rate{5.265617 / 1000.0, 60},
    qvpump::infusion_rate{5.270272 / 1000.0, 60},
    qvpump::infusion_rate{5.2749257 / 1000.0, 60},
    qvpump::infusion_rate{5.27958 / 1000.0, 60},
    qvpump::infusion_rate{5.2842345 / 1000.0, 60},
    qvpump::infusion_rate{5.2888894 / 1000.0, 60},
    qvpump::infusion_rate{5.2935433 / 1000.0, 60},
    qvpump::infusion_rate{5.2981977 / 1000.0, 60},
    qvpump::infusion_rate{5.3028526 / 1000.0, 60},
    qvpump::infusion_rate{5.307507 / 1000.0, 60},
    qvpump::infusion_rate{5.312161 / 1000.0, 60},
    qvpump::infusion_rate{5.316816 / 1000.0, 60},
    qvpump::infusion_rate{5.3214703 / 1000.0, 60},
    qvpump::infusion_rate{5.3261247 / 1000.0, 60},
    qvpump::infusion_rate{5.3307786 / 1000.0, 60},
    qvpump::infusion_rate{5.3354335 / 1000.0, 60},
    qvpump::infusion_rate{5.340088 / 1000.0, 60},
    qvpump::infusion_rate{5.344743 / 1000.0, 60},
    qvpump::infusion_rate{5.3493967 / 1000.0, 60},
    qvpump::infusion_rate{5.354051 / 1000.0, 60},
    qvpump::infusion_rate{5.3587055 / 1000.0, 60},
    qvpump::infusion_rate{5.3633604 / 1000.0, 60},
    qvpump::infusion_rate{5.3680143 / 1000.0, 60},
    qvpump::infusion_rate{5.3726687 / 1000.0, 60},
    qvpump::infusion_rate{5.377323 / 1000.0, 60},
    qvpump::infusion_rate{5.381977 / 1000.0, 60},
    qvpump::infusion_rate{5.386632 / 1000.0, 60},
    qvpump::infusion_rate{5.3912864 / 1000.0, 60},
    qvpump::infusion_rate{5.395941 / 1000.0, 60},
    qvpump::infusion_rate{5.4005957 / 1000.0, 60},
    qvpump::infusion_rate{5.4052496 / 1000.0, 60},
    qvpump::infusion_rate{5.409904 / 1000.0, 60},
    qvpump::infusion_rate{5.414559 / 1000.0, 60},
    qvpump::infusion_rate{5.4192133 / 1000.0, 60},
    qvpump::infusion_rate{5.423867 / 1000.0, 60},
    qvpump::infusion_rate{5.4285216 / 1000.0, 60},
    qvpump::infusion_rate{5.4331765 / 1000.0, 60},
    qvpump::infusion_rate{5.437831 / 1000.0, 60},
    qvpump::infusion_rate{5.442485 / 1000.0, 60},
    qvpump::infusion_rate{5.4471393 / 1000.0, 60},
    qvpump::infusion_rate{5.451794 / 1000.0, 60},
    qvpump::infusion_rate{5.4564486 / 1000.0, 60},
    qvpump::infusion_rate{5.4611025 / 1000.0, 60},
    qvpump::infusion_rate{5.465757 / 1000.0, 60},
    qvpump::infusion_rate{5.470412 / 1000.0, 60},
    qvpump::infusion_rate{5.475066 / 1000.0, 60},
    qvpump::infusion_rate{5.47972 / 1000.0, 60},
    qvpump::infusion_rate{5.484375 / 1000.0, 60},
    qvpump::infusion_rate{5.4890294 / 1000.0, 60},
    qvpump::infusion_rate{5.4936833 / 1000.0, 60},
    qvpump::infusion_rate{5.4983377 / 1000.0, 60},
    qvpump::infusion_rate{5.5029926 / 1000.0, 60},
    qvpump::infusion_rate{5.507647 / 1000.0, 60},
    qvpump::infusion_rate{5.512301 / 1000.0, 60},
    qvpump::infusion_rate{5.5169554 / 1000.0, 60},
    qvpump::infusion_rate{5.5216103 / 1000.0, 60},
    qvpump::infusion_rate{5.5262647 / 1000.0, 60},
    qvpump::infusion_rate{5.530927 / 1000.0, 60},
    qvpump::infusion_rate{5.535613 / 1000.0, 60},
    qvpump::infusion_rate{5.5402994 / 1000.0, 60},
    qvpump::infusion_rate{5.5449853 / 1000.0, 60},
    qvpump::infusion_rate{5.549672 / 1000.0, 60},
    qvpump::infusion_rate{5.5543585 / 1000.0, 60},
    qvpump::infusion_rate{5.5590444 / 1000.0, 60},
    qvpump::infusion_rate{5.563731 / 1000.0, 60},
    qvpump::infusion_rate{5.5684175 / 1000.0, 60},
    qvpump::infusion_rate{5.5731034 / 1000.0, 60},
    qvpump::infusion_rate{5.5777903 / 1000.0, 60},
    qvpump::infusion_rate{5.5824766 / 1000.0, 60},
    qvpump::infusion_rate{5.5871625 / 1000.0, 60},
    qvpump::infusion_rate{5.591849 / 1000.0, 60},
    qvpump::infusion_rate{5.5965357 / 1000.0, 60},
    qvpump::infusion_rate{5.6012216 / 1000.0, 60},
    qvpump::infusion_rate{5.605908 / 1000.0, 60},
    qvpump::infusion_rate{5.610594 / 1000.0, 60},
    qvpump::infusion_rate{5.6152806 / 1000.0, 60},
    qvpump::infusion_rate{5.619967 / 1000.0, 60},
    qvpump::infusion_rate{5.624653 / 1000.0, 60},
    qvpump::infusion_rate{5.6293397 / 1000.0, 60},
    qvpump::infusion_rate{5.6340256 / 1000.0, 60},
    qvpump::infusion_rate{5.638712 / 1000.0, 60},
    qvpump::infusion_rate{5.6433983 / 1000.0, 60},
    qvpump::infusion_rate{5.6480846 / 1000.0, 60},
    qvpump::infusion_rate{5.652771 / 1000.0, 60},
    qvpump::infusion_rate{5.6574574 / 1000.0, 60},
    qvpump::infusion_rate{5.6621437 / 1000.0, 60},
    qvpump::infusion_rate{5.66683 / 1000.0, 60},
    qvpump::infusion_rate{5.6715164 / 1000.0, 60},
    qvpump::infusion_rate{5.6762023 / 1000.0, 60},
    qvpump::infusion_rate{5.680889 / 1000.0, 60},
    qvpump::infusion_rate{5.685575 / 1000.0, 60},
    qvpump::infusion_rate{5.6902614 / 1000.0, 60},
    qvpump::infusion_rate{5.694948 / 1000.0, 60},
    qvpump::infusion_rate{5.699634 / 1000.0, 60},
    qvpump::infusion_rate{5.7043204 / 1000.0, 60},
    qvpump::infusion_rate{5.7090063 / 1000.0, 60},
    qvpump::infusion_rate{5.713693 / 1000.0, 60},
    qvpump::infusion_rate{5.7183795 / 1000.0, 60},
    qvpump::infusion_rate{5.7230654 / 1000.0, 60},
    qvpump::infusion_rate{5.7277517 / 1000.0, 60},
    qvpump::infusion_rate{5.732438 / 1000.0, 60},
    qvpump::infusion_rate{5.7371244 / 1000.0, 60},
    qvpump::infusion_rate{5.741811 / 1000.0, 60},
    qvpump::infusion_rate{5.7464967 / 1000.0, 60},
    qvpump::infusion_rate{5.7511835 / 1000.0, 60},
    qvpump::infusion_rate{5.7558694 / 1000.0, 60},
    qvpump::infusion_rate{5.7605557 / 1000.0, 60},
    qvpump::infusion_rate{5.7652426 / 1000.0, 60},
    qvpump::infusion_rate{5.7699285 / 1000.0, 60},
    qvpump::infusion_rate{5.774615 / 1000.0, 60},
    qvpump::infusion_rate{5.7793007 / 1000.0, 60},
    qvpump::infusion_rate{5.783987 / 1000.0, 60},
    qvpump::infusion_rate{5.788674 / 1000.0, 60},
    qvpump::infusion_rate{5.7933598 / 1000.0, 60},
    qvpump::infusion_rate{5.798046 / 1000.0, 60},
    qvpump::infusion_rate{5.8027325 / 1000.0, 60},
    qvpump::infusion_rate{5.807419 / 1000.0, 60},
    qvpump::infusion_rate{5.812105 / 1000.0, 60},
    qvpump::infusion_rate{5.816792 / 1000.0, 60},
    qvpump::infusion_rate{5.821478 / 1000.0, 60},
    qvpump::infusion_rate{5.8261642 / 1000.0, 60},
    qvpump::infusion_rate{5.83085 / 1000.0, 60},
    qvpump::infusion_rate{5.835537 / 1000.0, 60},
    qvpump::infusion_rate{5.8402233 / 1000.0, 60},
    qvpump::infusion_rate{5.844909 / 1000.0, 60},
    qvpump::infusion_rate{5.849596 / 1000.0, 60},
    qvpump::infusion_rate{5.854282 / 1000.0, 60},
    qvpump::infusion_rate{5.8589683 / 1000.0, 60},
    qvpump::infusion_rate{5.863655 / 1000.0, 60},
    qvpump::infusion_rate{5.8683405 / 1000.0, 60},
    qvpump::infusion_rate{5.8730273 / 1000.0, 60},
    qvpump::infusion_rate{5.877713 / 1000.0, 60},
    qvpump::infusion_rate{5.8823996 / 1000.0, 60},
    qvpump::infusion_rate{5.8870864 / 1000.0, 60},
    qvpump::infusion_rate{5.8917723 / 1000.0, 60},
    qvpump::infusion_rate{5.8964586 / 1000.0, 60},
    qvpump::infusion_rate{5.9011445 / 1000.0, 60},
    qvpump::infusion_rate{5.9058824 / 1000.0, 60},
    qvpump::infusion_rate{5.9106207 / 1000.0, 60},
    qvpump::infusion_rate{5.9153585 / 1000.0, 60},
    qvpump::infusion_rate{5.920097 / 1000.0, 60},
    qvpump::infusion_rate{5.924835 / 1000.0, 60},
    qvpump::infusion_rate{5.9295735 / 1000.0, 60},
    qvpump::infusion_rate{5.934312 / 1000.0, 60},
    qvpump::infusion_rate{5.9390492 / 1000.0, 60},
    qvpump::infusion_rate{5.9437876 / 1000.0, 60},
    qvpump::infusion_rate{5.948526 / 1000.0, 60},
    qvpump::infusion_rate{5.953264 / 1000.0, 60},
    qvpump::infusion_rate{5.9580026 / 1000.0, 60},
    qvpump::infusion_rate{5.9627404 / 1000.0, 60},
    qvpump::infusion_rate{5.9674788 / 1000.0, 60},
    qvpump::infusion_rate{5.972217 / 1000.0, 60},
    qvpump::infusion_rate{5.9769554 / 1000.0, 60},
    qvpump::infusion_rate{5.9816937 / 1000.0, 60},
    qvpump::infusion_rate{5.986432 / 1000.0, 60},
    qvpump::infusion_rate{5.99117 / 1000.0, 60},
    qvpump::infusion_rate{5.995908 / 1000.0, 60},
    qvpump::infusion_rate{6.0006466 / 1000.0, 60},
    qvpump::infusion_rate{6.0053844 / 1000.0, 60},
    qvpump::infusion_rate{6.0101223 / 1000.0, 60},
    qvpump::infusion_rate{6.0148606 / 1000.0, 60},
    qvpump::infusion_rate{6.019599 / 1000.0, 60},
    qvpump::infusion_rate{6.0243373 / 1000.0, 60},
    qvpump::infusion_rate{6.0290756 / 1000.0, 60},
    qvpump::infusion_rate{6.0338135 / 1000.0, 60},
    qvpump::infusion_rate{6.038552 / 1000.0, 60},
    qvpump::infusion_rate{6.04329 / 1000.0, 60},
    qvpump::infusion_rate{6.0480285 / 1000.0, 60},
    qvpump::infusion_rate{6.052767 / 1000.0, 60},
    qvpump::infusion_rate{6.057504 / 1000.0, 60},
    qvpump::infusion_rate{6.0622425 / 1000.0, 60},
    qvpump::infusion_rate{6.066981 / 1000.0, 60},
    qvpump::infusion_rate{6.071719 / 1000.0, 60},
    qvpump::infusion_rate{6.076457 / 1000.0, 60},
    qvpump::infusion_rate{6.081196 / 1000.0, 60},
    qvpump::infusion_rate{6.0859337 / 1000.0, 60},
    qvpump::infusion_rate{6.090672 / 1000.0, 60},
    qvpump::infusion_rate{6.0954103 / 1000.0, 60},
    qvpump::infusion_rate{6.1001487 / 1000.0, 60},
    qvpump::infusion_rate{6.104887 / 1000.0, 60},
    qvpump::infusion_rate{6.1096244 / 1000.0, 60},
    qvpump::infusion_rate{6.1143627 / 1000.0, 60},
    qvpump::infusion_rate{6.119101 / 1000.0, 60},
    qvpump::infusion_rate{6.1238394 / 1000.0, 60},
    qvpump::infusion_rate{6.128577 / 1000.0, 60},
    qvpump::infusion_rate{6.1333156 / 1000.0, 60},
    qvpump::infusion_rate{6.138054 / 1000.0, 60},
    qvpump::infusion_rate{6.142792 / 1000.0, 60},
    qvpump::infusion_rate{6.1475306 / 1000.0, 60},
    qvpump::infusion_rate{6.152269 / 1000.0, 60},
    qvpump::infusion_rate{6.157007 / 1000.0, 60},
    qvpump::infusion_rate{6.161745 / 1000.0, 60},
    qvpump::infusion_rate{6.1664834 / 1000.0, 60},
    qvpump::infusion_rate{6.1712217 / 1000.0, 60},
    qvpump::infusion_rate{6.1759596 / 1000.0, 60},
    qvpump::infusion_rate{6.1806974 / 1000.0, 60},
    qvpump::infusion_rate{6.185436 / 1000.0, 60},
    qvpump::infusion_rate{6.190174 / 1000.0, 60},
    qvpump::infusion_rate{6.1949124 / 1000.0, 60},
    qvpump::infusion_rate{6.199651 / 1000.0, 60},
    qvpump::infusion_rate{6.2043886 / 1000.0, 60},
    qvpump::infusion_rate{6.209127 / 1000.0, 60},
    qvpump::infusion_rate{6.2138653 / 1000.0, 60},
    qvpump::infusion_rate{6.2186036 / 1000.0, 60},
    qvpump::infusion_rate{6.223342 / 1000.0, 60},
    qvpump::infusion_rate{6.2282 / 1000.0, 60},
    qvpump::infusion_rate{6.2332397 / 1000.0, 60},
    qvpump::infusion_rate{6.23828 / 1000.0, 60},
    qvpump::infusion_rate{6.24332 / 1000.0, 60},
    qvpump::infusion_rate{6.24836 / 1000.0, 60},
    qvpump::infusion_rate{6.2534003 / 1000.0, 60},
    qvpump::infusion_rate{6.25844 / 1000.0, 60},
    qvpump::infusion_rate{6.26348 / 1000.0, 60},
    qvpump::infusion_rate{6.2685204 / 1000.0, 60},
    qvpump::infusion_rate{6.2735605 / 1000.0, 60},
    qvpump::infusion_rate{6.2786007 / 1000.0, 60},
    qvpump::infusion_rate{6.28364 / 1000.0, 60},
    qvpump::infusion_rate{6.2886806 / 1000.0, 60},
    qvpump::infusion_rate{6.2937207 / 1000.0, 60},
    qvpump::infusion_rate{6.29876 / 1000.0, 60},
    qvpump::infusion_rate{6.3038 / 1000.0, 60},
    qvpump::infusion_rate{6.3088403 / 1000.0, 60},
    qvpump::infusion_rate{6.3138804 / 1000.0, 60},
    qvpump::infusion_rate{6.3189206 / 1000.0, 60},
    qvpump::infusion_rate{6.3239603 / 1000.0, 60},
    qvpump::infusion_rate{6.3290005 / 1000.0, 60},
    qvpump::infusion_rate{6.3340406 / 1000.0, 60},
    qvpump::infusion_rate{6.339081 / 1000.0, 60},
    qvpump::infusion_rate{6.344121 / 1000.0, 60},
    qvpump::infusion_rate{6.3491607 / 1000.0, 60},
    qvpump::infusion_rate{6.3542004 / 1000.0, 60},
    qvpump::infusion_rate{6.3592405 / 1000.0, 60},
    qvpump::infusion_rate{6.36428 / 1000.0, 60},
    qvpump::infusion_rate{6.3693204 / 1000.0, 60},
    qvpump::infusion_rate{6.3743606 / 1000.0, 60},
    qvpump::infusion_rate{6.3794007 / 1000.0, 60},
    qvpump::infusion_rate{6.3844404 / 1000.0, 60},
    qvpump::infusion_rate{6.3894806 / 1000.0, 60},
    qvpump::infusion_rate{6.3945208 / 1000.0, 60},
    qvpump::infusion_rate{6.399561 / 1000.0, 60},
    qvpump::infusion_rate{6.404601 / 1000.0, 60},
    qvpump::infusion_rate{6.4096403 / 1000.0, 60},
    qvpump::infusion_rate{6.4146805 / 1000.0, 60},
    qvpump::infusion_rate{6.4197206 / 1000.0, 60},
    qvpump::infusion_rate{6.4247613 / 1000.0, 60},
    qvpump::infusion_rate{6.4298005 / 1000.0, 60},
    qvpump::infusion_rate{6.4348407 / 1000.0, 60},
    qvpump::infusion_rate{6.439881 / 1000.0, 60},
    qvpump::infusion_rate{6.444921 / 1000.0, 60},
    qvpump::infusion_rate{6.4499607 / 1000.0, 60},
    qvpump::infusion_rate{6.455001 / 1000.0, 60},
    qvpump::infusion_rate{6.460041 / 1000.0, 60},
    qvpump::infusion_rate{6.465081 / 1000.0, 60},
    qvpump::infusion_rate{6.4701204 / 1000.0, 60},
    qvpump::infusion_rate{6.4751606 / 1000.0, 60},
    qvpump::infusion_rate{6.4802012 / 1000.0, 60},
    qvpump::infusion_rate{6.4852414 / 1000.0, 60},
    qvpump::infusion_rate{6.4902816 / 1000.0, 60},
    qvpump::infusion_rate{6.495321 / 1000.0, 60},
    qvpump::infusion_rate{6.500361 / 1000.0, 60},
    qvpump::infusion_rate{6.505401 / 1000.0, 60},
    qvpump::infusion_rate{6.5104413 / 1000.0, 60},
    qvpump::infusion_rate{6.515481 / 1000.0, 60},
    qvpump::infusion_rate{6.520521 / 1000.0, 60},
    qvpump::infusion_rate{6.5255604 / 1000.0, 60},
    qvpump::infusion_rate{6.5306015 / 1000.0, 60},
    qvpump::infusion_rate{6.5356417 / 1000.0, 60},
    qvpump::infusion_rate{6.5406814 / 1000.0, 60},
    qvpump::infusion_rate{6.5457215 / 1000.0, 60},
    qvpump::infusion_rate{6.5507607 / 1000.0, 60},
    qvpump::infusion_rate{6.555801 / 1000.0, 60},
    qvpump::infusion_rate{6.560841 / 1000.0, 60},
    qvpump::infusion_rate{6.5658813 / 1000.0, 60},
    qvpump::infusion_rate{6.5709214 / 1000.0, 60},
    qvpump::infusion_rate{6.575961 / 1000.0, 60},
    qvpump::infusion_rate{6.5810013 / 1000.0, 60},
    qvpump::infusion_rate{6.5860415 / 1000.0, 60},
    qvpump::infusion_rate{6.5910816 / 1000.0, 60},
    qvpump::infusion_rate{6.596122 / 1000.0, 60},
    qvpump::infusion_rate{6.6011615 / 1000.0, 60},
    qvpump::infusion_rate{6.6062016 / 1000.0, 60},
    qvpump::infusion_rate{6.6112413 / 1000.0, 60},
    qvpump::infusion_rate{6.616281 / 1000.0, 60},
    qvpump::infusion_rate{6.621321 / 1000.0, 60},
    qvpump::infusion_rate{6.6263614 / 1000.0, 60},
    qvpump::infusion_rate{6.6314015 / 1000.0, 60},
    qvpump::infusion_rate{6.6364417 / 1000.0, 60},
    qvpump::infusion_rate{6.6414814 / 1000.0, 60},
    qvpump::infusion_rate{6.6465216 / 1000.0, 60},
    qvpump::infusion_rate{6.6515617 / 1000.0, 60},
    qvpump::infusion_rate{6.656602 / 1000.0, 60},
    qvpump::infusion_rate{6.661644 / 1000.0, 60},
    qvpump::infusion_rate{6.66673 / 1000.0, 60},
    qvpump::infusion_rate{6.671817 / 1000.0, 60},
    qvpump::infusion_rate{6.6769037 / 1000.0, 60},
    qvpump::infusion_rate{6.6819906 / 1000.0, 60},
    qvpump::infusion_rate{6.6870766 / 1000.0, 60},
    qvpump::infusion_rate{6.6921635 / 1000.0, 60},
    qvpump::infusion_rate{6.6972494 / 1000.0, 60},
    qvpump::infusion_rate{6.7023363 / 1000.0, 60},
    qvpump::infusion_rate{6.7074227 / 1000.0, 60},
    qvpump::infusion_rate{6.712509 / 1000.0, 60},
    qvpump::infusion_rate{6.7175956 / 1000.0, 60},
    qvpump::infusion_rate{6.7226825 / 1000.0, 60},
    qvpump::infusion_rate{6.727769 / 1000.0, 60},
    qvpump::infusion_rate{6.732856 / 1000.0, 60},
    qvpump::infusion_rate{6.737942 / 1000.0, 60},
    qvpump::infusion_rate{6.7430286 / 1000.0, 60},
    qvpump::infusion_rate{6.748115 / 1000.0, 60},
    qvpump::infusion_rate{6.753202 / 1000.0, 60},
    qvpump::infusion_rate{6.758288 / 1000.0, 60},
    qvpump::infusion_rate{6.763375 / 1000.0, 60},
    qvpump::infusion_rate{6.7684608 / 1000.0, 60},
    qvpump::infusion_rate{6.7735476 / 1000.0, 60},
    qvpump::infusion_rate{6.778634 / 1000.0, 60},
    qvpump::infusion_rate{6.7837214 / 1000.0, 60},
    qvpump::infusion_rate{6.7888074 / 1000.0, 60},
    qvpump::infusion_rate{6.7938943 / 1000.0, 60},
    qvpump::infusion_rate{6.79898 / 1000.0, 60},
    qvpump::infusion_rate{6.804067 / 1000.0, 60},
    qvpump::infusion_rate{6.8091536 / 1000.0, 60},
    qvpump::infusion_rate{6.81424 / 1000.0, 60},
    qvpump::infusion_rate{6.8193264 / 1000.0, 60},
    qvpump::infusion_rate{6.8244133 / 1000.0, 60},
    qvpump::infusion_rate{6.8294992 / 1000.0, 60},
    qvpump::infusion_rate{6.8345866 / 1000.0, 60},
    qvpump::infusion_rate{6.839673 / 1000.0, 60},
    qvpump::infusion_rate{6.84476 / 1000.0, 60},
    qvpump::infusion_rate{6.849846 / 1000.0, 60},
    qvpump::infusion_rate{6.854933 / 1000.0, 60},
    qvpump::infusion_rate{6.8600187 / 1000.0, 60},
    qvpump::infusion_rate{6.865134 / 1000.0, 60},
    qvpump::infusion_rate{6.870288 / 1000.0, 60},
    qvpump::infusion_rate{6.875442 / 1000.0, 60},
    qvpump::infusion_rate{6.880596 / 1000.0, 60},
    qvpump::infusion_rate{6.8857512 / 1000.0, 60},
    qvpump::infusion_rate{6.8909054 / 1000.0, 60},
    qvpump::infusion_rate{6.89606 / 1000.0, 60},
    qvpump::infusion_rate{6.9012146 / 1000.0, 60},
    qvpump::infusion_rate{6.9063687 / 1000.0, 60},
    qvpump::infusion_rate{6.911523 / 1000.0, 60},
    qvpump::infusion_rate{6.9166775 / 1000.0, 60},
    qvpump::infusion_rate{6.921832 / 1000.0, 60},
    qvpump::infusion_rate{6.9269857 / 1000.0, 60},
    qvpump::infusion_rate{6.9321404 / 1000.0, 60},
    qvpump::infusion_rate{6.937295 / 1000.0, 60},
    qvpump::infusion_rate{6.942449 / 1000.0, 60},
    qvpump::infusion_rate{6.947603 / 1000.0, 60},
    qvpump::infusion_rate{6.9527583 / 1000.0, 60},
    qvpump::infusion_rate{6.9579124 / 1000.0, 60},
    qvpump::infusion_rate{6.9630666 / 1000.0, 60},
    qvpump::infusion_rate{6.9682207 / 1000.0, 60},
    qvpump::infusion_rate{6.973375 / 1000.0, 60},
    qvpump::infusion_rate{6.97853 / 1000.0, 60},
    qvpump::infusion_rate{6.983684 / 1000.0, 60},
    qvpump::infusion_rate{6.988839 / 1000.0, 60},
    qvpump::infusion_rate{6.9939933 / 1000.0, 60},
    qvpump::infusion_rate{6.9991474 / 1000.0, 60},
    qvpump::infusion_rate{7.0043015 / 1000.0, 60},
    qvpump::infusion_rate{7.0094557 / 1000.0, 60},
    qvpump::infusion_rate{7.0146103 / 1000.0, 60},
    qvpump::infusion_rate{7.019765 / 1000.0, 60},
    qvpump::infusion_rate{7.024919 / 1000.0, 60},
    qvpump::infusion_rate{7.030073 / 1000.0, 60},
    qvpump::infusion_rate{7.0352273 / 1000.0, 60},
    qvpump::infusion_rate{7.0403824 / 1000.0, 60},
    qvpump::infusion_rate{7.0455365 / 1000.0, 60},
    qvpump::infusion_rate{7.050691 / 1000.0, 60},
    qvpump::infusion_rate{7.0558453 / 1000.0, 60},
    qvpump::infusion_rate{7.0609994 / 1000.0, 60},
    qvpump::infusion_rate{7.0661535 / 1000.0, 60},
    qvpump::infusion_rate{7.071282 / 1000.0, 60},
    qvpump::infusion_rate{7.076402 / 1000.0, 60},
    qvpump::infusion_rate{7.081523 / 1000.0, 60},
    qvpump::infusion_rate{7.086643 / 1000.0, 60},
    qvpump::infusion_rate{7.0917635 / 1000.0, 60},
    qvpump::infusion_rate{7.0968843 / 1000.0, 60},
    qvpump::infusion_rate{7.102005 / 1000.0, 60},
    qvpump::infusion_rate{7.1071253 / 1000.0, 60},
    qvpump::infusion_rate{7.112245 / 1000.0, 60},
    qvpump::infusion_rate{7.117366 / 1000.0, 60},
    qvpump::infusion_rate{7.122486 / 1000.0, 60},
    qvpump::infusion_rate{7.1276064 / 1000.0, 60},
    qvpump::infusion_rate{7.132727 / 1000.0, 60},
    qvpump::infusion_rate{7.1378474 / 1000.0, 60},
    qvpump::infusion_rate{7.142968 / 1000.0, 60},
    qvpump::infusion_rate{7.1480885 / 1000.0, 60},
    qvpump::infusion_rate{7.153209 / 1000.0, 60},
    qvpump::infusion_rate{7.1583295 / 1000.0, 60},
    qvpump::infusion_rate{7.1634502 / 1000.0, 60},
    qvpump::infusion_rate{7.1685705 / 1000.0, 60},
    qvpump::infusion_rate{7.1736903 / 1000.0, 60},
    qvpump::infusion_rate{7.178811 / 1000.0, 60},
    qvpump::infusion_rate{7.1839314 / 1000.0, 60},
    qvpump::infusion_rate{7.1890516 / 1000.0, 60},
    qvpump::infusion_rate{7.1941724 / 1000.0, 60},
    qvpump::infusion_rate{7.1992927 / 1000.0, 60},
    qvpump::infusion_rate{7.2044134 / 1000.0, 60},
    qvpump::infusion_rate{7.2095337 / 1000.0, 60},
    qvpump::infusion_rate{7.2146544 / 1000.0, 60},
    qvpump::infusion_rate{7.2197747 / 1000.0, 60},
    qvpump::infusion_rate{7.2248955 / 1000.0, 60},
    qvpump::infusion_rate{7.2300158 / 1000.0, 60},
    qvpump::infusion_rate{7.2351356 / 1000.0, 60},
    qvpump::infusion_rate{7.2402563 / 1000.0, 60},
    qvpump::infusion_rate{7.2453775 / 1000.0, 60},
    qvpump::infusion_rate{7.250498 / 1000.0, 60},
    qvpump::infusion_rate{7.2556176 / 1000.0, 60},
    qvpump::infusion_rate{7.2607384 / 1000.0, 60},
    qvpump::infusion_rate{7.2658587 / 1000.0, 60},
    qvpump::infusion_rate{7.270979 / 1000.0, 60},
    qvpump::infusion_rate{7.2760997 / 1000.0, 60},
    qvpump::infusion_rate{7.2812204 / 1000.0, 60},
    qvpump::infusion_rate{7.2863407 / 1000.0, 60},
    qvpump::infusion_rate{7.291461 / 1000.0, 60},
    qvpump::infusion_rate{7.2965817 / 1000.0, 60},
    qvpump::infusion_rate{7.301702 / 1000.0, 60},
    qvpump::infusion_rate{7.306823 / 1000.0, 60},
    qvpump::infusion_rate{7.311943 / 1000.0, 60},
    qvpump::infusion_rate{7.317064 / 1000.0, 60},
    qvpump::infusion_rate{7.322184 / 1000.0, 60},
    qvpump::infusion_rate{7.32742 / 1000.0, 60},
    qvpump::infusion_rate{7.332676 / 1000.0, 60},
    qvpump::infusion_rate{7.337932 / 1000.0, 60},
    qvpump::infusion_rate{7.3431883 / 1000.0, 60},
    qvpump::infusion_rate{7.348445 / 1000.0, 60},
    qvpump::infusion_rate{7.3537 / 1000.0, 60},
    qvpump::infusion_rate{7.358956 / 1000.0, 60},
    qvpump::infusion_rate{7.364212 / 1000.0, 60},
    qvpump::infusion_rate{7.369468 / 1000.0, 60},
    qvpump::infusion_rate{7.374724 / 1000.0, 60},
    qvpump::infusion_rate{7.37998 / 1000.0, 60},
    qvpump::infusion_rate{7.385236 / 1000.0, 60},
    qvpump::infusion_rate{7.390492 / 1000.0, 60},
    qvpump::infusion_rate{7.395748 / 1000.0, 60},
    qvpump::infusion_rate{7.401004 / 1000.0, 60},
    qvpump::infusion_rate{7.40626 / 1000.0, 60},
    qvpump::infusion_rate{7.411516 / 1000.0, 60},
    qvpump::infusion_rate{7.416772 / 1000.0, 60},
    qvpump::infusion_rate{7.422028 / 1000.0, 60},
    qvpump::infusion_rate{7.427284 / 1000.0, 60},
    qvpump::infusion_rate{7.4325395 / 1000.0, 60},
    qvpump::infusion_rate{7.437795 / 1000.0, 60},
    qvpump::infusion_rate{7.4430513 / 1000.0, 60},
    qvpump::infusion_rate{7.448307 / 1000.0, 60},
    qvpump::infusion_rate{7.4535637 / 1000.0, 60},
    qvpump::infusion_rate{7.45882 / 1000.0, 60},
    qvpump::infusion_rate{7.464075 / 1000.0, 60},
    qvpump::infusion_rate{7.4693313 / 1000.0, 60},
    qvpump::infusion_rate{7.474587 / 1000.0, 60},
    qvpump::infusion_rate{7.479861 / 1000.0, 60},
    qvpump::infusion_rate{7.4851522 / 1000.0, 60},
    qvpump::infusion_rate{7.4904428 / 1000.0, 60},
    qvpump::infusion_rate{7.4957333 / 1000.0, 60},
    qvpump::infusion_rate{7.501024 / 1000.0, 60},
    qvpump::infusion_rate{7.506315 / 1000.0, 60},
    qvpump::infusion_rate{7.5116057 / 1000.0, 60},
    qvpump::infusion_rate{7.5168962 / 1000.0, 60},
    qvpump::infusion_rate{7.5221877 / 1000.0, 60},
    qvpump::infusion_rate{7.527478 / 1000.0, 60},
    qvpump::infusion_rate{7.5327687 / 1000.0, 60},
    qvpump::infusion_rate{7.538059 / 1000.0, 60},
    qvpump::infusion_rate{7.5433497 / 1000.0, 60},
    qvpump::infusion_rate{7.548641 / 1000.0, 60},
    qvpump::infusion_rate{7.5539317 / 1000.0, 60},
    qvpump::infusion_rate{7.5592227 / 1000.0, 60},
    qvpump::infusion_rate{7.564513 / 1000.0, 60},
    qvpump::infusion_rate{7.569804 / 1000.0, 60},
    qvpump::infusion_rate{7.5750947 / 1000.0, 60},
    qvpump::infusion_rate{7.580385 / 1000.0, 60},
    qvpump::infusion_rate{7.585676 / 1000.0, 60},
    qvpump::infusion_rate{7.590967 / 1000.0, 60},
    qvpump::infusion_rate{7.5962577 / 1000.0, 60},
    qvpump::infusion_rate{7.601548 / 1000.0, 60},
    qvpump::infusion_rate{7.606839 / 1000.0, 60},
    qvpump::infusion_rate{7.61213 / 1000.0, 60},
    qvpump::infusion_rate{7.617421 / 1000.0, 60},
    qvpump::infusion_rate{7.6227117 / 1000.0, 60},
    qvpump::infusion_rate{7.628002 / 1000.0, 60},
    qvpump::infusion_rate{7.633293 / 1000.0, 60},
    qvpump::infusion_rate{7.6385837 / 1000.0, 60},
    qvpump::infusion_rate{7.6438746 / 1000.0, 60},
    qvpump::infusion_rate{7.649165 / 1000.0, 60},
    qvpump::infusion_rate{7.654456 / 1000.0, 60},
    qvpump::infusion_rate{7.6597466 / 1000.0, 60},
    qvpump::infusion_rate{7.6650376 / 1000.0, 60},
    qvpump::infusion_rate{7.670328 / 1000.0, 60},
    qvpump::infusion_rate{7.675619 / 1000.0, 60},
    qvpump::infusion_rate{7.68091 / 1000.0, 60},
    qvpump::infusion_rate{7.6862006 / 1000.0, 60},
    qvpump::infusion_rate{7.69143 / 1000.0, 60},
    qvpump::infusion_rate{7.6966515 / 1000.0, 60},
    qvpump::infusion_rate{7.701872 / 1000.0, 60},
    qvpump::infusion_rate{7.7070932 / 1000.0, 60},
    qvpump::infusion_rate{7.712314 / 1000.0, 60},
    qvpump::infusion_rate{7.7175364 / 1000.0, 60},
    qvpump::infusion_rate{7.722757 / 1000.0, 60},
    qvpump::infusion_rate{7.727978 / 1000.0, 60},
    qvpump::infusion_rate{7.733199 / 1000.0, 60},
    qvpump::infusion_rate{7.7384205 / 1000.0, 60},
    qvpump::infusion_rate{7.7436414 / 1000.0, 60},
    qvpump::infusion_rate{7.7488627 / 1000.0, 60},
    qvpump::infusion_rate{7.7540836 / 1000.0, 60},
    qvpump::infusion_rate{7.759305 / 1000.0, 60},
    qvpump::infusion_rate{7.7645254 / 1000.0, 60},
    qvpump::infusion_rate{7.7697477 / 1000.0, 60},
    qvpump::infusion_rate{7.774968 / 1000.0, 60},
    qvpump::infusion_rate{7.78019 / 1000.0, 60},
    qvpump::infusion_rate{7.7854104 / 1000.0, 60},
    qvpump::infusion_rate{7.790632 / 1000.0, 60},
    qvpump::infusion_rate{7.7958527 / 1000.0, 60},
    qvpump::infusion_rate{7.801074 / 1000.0, 60},
    qvpump::infusion_rate{7.806295 / 1000.0, 60},
    qvpump::infusion_rate{7.8115163 / 1000.0, 60},
    qvpump::infusion_rate{7.8167367 / 1000.0, 60},
    qvpump::infusion_rate{7.8219585 / 1000.0, 60},
    qvpump::infusion_rate{7.82718 / 1000.0, 60},
    qvpump::infusion_rate{7.8324013 / 1000.0, 60},
    qvpump::infusion_rate{7.8376217 / 1000.0, 60},
    qvpump::infusion_rate{7.842843 / 1000.0, 60},
    qvpump::infusion_rate{7.848064 / 1000.0, 60},
    qvpump::infusion_rate{7.8532853 / 1000.0, 60},
    qvpump::infusion_rate{7.858506 / 1000.0, 60},
    qvpump::infusion_rate{7.8637276 / 1000.0, 60},
    qvpump::infusion_rate{7.8689485 / 1000.0, 60},
    qvpump::infusion_rate{7.87417 / 1000.0, 60},
    qvpump::infusion_rate{7.879391 / 1000.0, 60},
    qvpump::infusion_rate{7.8846126 / 1000.0, 60},
    qvpump::infusion_rate{7.8898335 / 1000.0, 60},
    qvpump::infusion_rate{7.8950715 / 1000.0, 60},
    qvpump::infusion_rate{7.900362 / 1000.0, 60},
    qvpump::infusion_rate{7.905653 / 1000.0, 60},
    qvpump::infusion_rate{7.9109435 / 1000.0, 60},
    qvpump::infusion_rate{7.9162345 / 1000.0, 60},
    qvpump::infusion_rate{7.921525 / 1000.0, 60},
    qvpump::infusion_rate{7.9268165 / 1000.0, 60},
    qvpump::infusion_rate{7.932107 / 1000.0, 60},
    qvpump::infusion_rate{7.9373975 / 1000.0, 60},
    qvpump::infusion_rate{7.942688 / 1000.0, 60},
    qvpump::infusion_rate{7.9479785 / 1000.0, 60},
    qvpump::infusion_rate{7.95327 / 1000.0, 60},
    qvpump::infusion_rate{7.9585605 / 1000.0, 60},
    qvpump::infusion_rate{7.963851 / 1000.0, 60},
    qvpump::infusion_rate{7.969142 / 1000.0, 60},
    qvpump::infusion_rate{7.9744325 / 1000.0, 60},
    qvpump::infusion_rate{7.9797235 / 1000.0, 60},
    qvpump::infusion_rate{7.985014 / 1000.0, 60},
    qvpump::infusion_rate{7.9903045 / 1000.0, 60},
    qvpump::infusion_rate{7.995596 / 1000.0, 60},
    qvpump::infusion_rate{8.000887 / 1000.0, 60},
    qvpump::infusion_rate{8.006177 / 1000.0, 60},
    qvpump::infusion_rate{8.011468 / 1000.0, 60},
    qvpump::infusion_rate{8.016758 / 1000.0, 60},
    qvpump::infusion_rate{8.022049 / 1000.0, 60},
    qvpump::infusion_rate{8.02734 / 1000.0, 60},
    qvpump::infusion_rate{8.032631 / 1000.0, 60},
    qvpump::infusion_rate{8.037922 / 1000.0, 60},
    qvpump::infusion_rate{8.043213 / 1000.0, 60},
    qvpump::infusion_rate{8.048503 / 1000.0, 60},
    qvpump::infusion_rate{8.053794 / 1000.0, 60},
    qvpump::infusion_rate{8.059085 / 1000.0, 60},
    qvpump::infusion_rate{8.064375 / 1000.0, 60},
    qvpump::infusion_rate{8.069666 / 1000.0, 60},
    qvpump::infusion_rate{8.074957 / 1000.0, 60},
    qvpump::infusion_rate{8.080247 / 1000.0, 60},
    qvpump::infusion_rate{8.085539 / 1000.0, 60},
    qvpump::infusion_rate{8.090829 / 1000.0, 60},
    qvpump::infusion_rate{8.09612 / 1000.0, 60},
    qvpump::infusion_rate{8.101411 / 1000.0, 60},
    qvpump::infusion_rate{8.10668 / 1000.0, 60},
    qvpump::infusion_rate{8.111937 / 1000.0, 60},
    qvpump::infusion_rate{8.117192 / 1000.0, 60},
    qvpump::infusion_rate{8.122448 / 1000.0, 60},
    qvpump::infusion_rate{8.127704 / 1000.0, 60},
    qvpump::infusion_rate{8.132959 / 1000.0, 60},
    qvpump::infusion_rate{8.138216 / 1000.0, 60},
    qvpump::infusion_rate{8.143472 / 1000.0, 60},
    qvpump::infusion_rate{8.148728 / 1000.0, 60},
    qvpump::infusion_rate{8.153984 / 1000.0, 60},
    qvpump::infusion_rate{8.15924 / 1000.0, 60},
    qvpump::infusion_rate{8.164495 / 1000.0, 60},
    qvpump::infusion_rate{8.169751 / 1000.0, 60},
    qvpump::infusion_rate{8.175008 / 1000.0, 60},
    qvpump::infusion_rate{8.1802635 / 1000.0, 60},
    qvpump::infusion_rate{8.185519 / 1000.0, 60},
    qvpump::infusion_rate{8.190775 / 1000.0, 60},
    qvpump::infusion_rate{8.196032 / 1000.0, 60},
    qvpump::infusion_rate{8.201287 / 1000.0, 60},
    qvpump::infusion_rate{8.206543 / 1000.0, 60},
    qvpump::infusion_rate{8.2118 / 1000.0, 60},
    qvpump::infusion_rate{8.217055 / 1000.0, 60},
    qvpump::infusion_rate{8.222311 / 1000.0, 60},
    qvpump::infusion_rate{8.227568 / 1000.0, 60},
    qvpump::infusion_rate{8.232823 / 1000.0, 60},
    qvpump::infusion_rate{8.238079 / 1000.0, 60},
    qvpump::infusion_rate{8.243336 / 1000.0, 60},
    qvpump::infusion_rate{8.248591 / 1000.0, 60},
    qvpump::infusion_rate{8.253847 / 1000.0, 60},
    qvpump::infusion_rate{8.259104 / 1000.0, 60},
    qvpump::infusion_rate{8.264359 / 1000.0, 60},
    qvpump::infusion_rate{8.269615 / 1000.0, 60},
    qvpump::infusion_rate{8.274871 / 1000.0, 60},
    qvpump::infusion_rate{8.280127 / 1000.0, 60},
    qvpump::infusion_rate{8.285382 / 1000.0, 60},
    qvpump::infusion_rate{8.290639 / 1000.0, 60},
    qvpump::infusion_rate{8.295896 / 1000.0, 60},
    qvpump::infusion_rate{8.301151 / 1000.0, 60},
    qvpump::infusion_rate{8.306407 / 1000.0, 60},
    qvpump::infusion_rate{8.311663 / 1000.0, 60},
    qvpump::infusion_rate{8.316885 / 1000.0, 60},
    qvpump::infusion_rate{8.322106 / 1000.0, 60},
    qvpump::infusion_rate{8.327327 / 1000.0, 60},
    qvpump::infusion_rate{8.332548 / 1000.0, 60},
    qvpump::infusion_rate{8.337769 / 1000.0, 60},
    qvpump::infusion_rate{8.342991 / 1000.0, 60},
    qvpump::infusion_rate{8.348211 / 1000.0, 60},
    qvpump::infusion_rate{8.353433 / 1000.0, 60},
    qvpump::infusion_rate{8.358654 / 1000.0, 60},
    qvpump::infusion_rate{8.363875 / 1000.0, 60},
    qvpump::infusion_rate{8.369096 / 1000.0, 60},
    qvpump::infusion_rate{8.374317 / 1000.0, 60},
    qvpump::infusion_rate{8.379539 / 1000.0, 60},
    qvpump::infusion_rate{8.38476 / 1000.0, 60},
    qvpump::infusion_rate{8.38998 / 1000.0, 60},
    qvpump::infusion_rate{8.395202 / 1000.0, 60},
    qvpump::infusion_rate{8.400423 / 1000.0, 60},
    qvpump::infusion_rate{8.405643 / 1000.0, 60},
    qvpump::infusion_rate{8.410866 / 1000.0, 60},
    qvpump::infusion_rate{8.416086 / 1000.0, 60},
    qvpump::infusion_rate{8.421308 / 1000.0, 60},
    qvpump::infusion_rate{8.426529 / 1000.0, 60},
    qvpump::infusion_rate{8.43175 / 1000.0, 60},
    qvpump::infusion_rate{8.436971 / 1000.0, 60},
    qvpump::infusion_rate{8.442192 / 1000.0, 60},
    qvpump::infusion_rate{8.447413 / 1000.0, 60},
    qvpump::infusion_rate{8.452635 / 1000.0, 60},
    qvpump::infusion_rate{8.457855 / 1000.0, 60},
    qvpump::infusion_rate{8.463078 / 1000.0, 60},
    qvpump::infusion_rate{8.468298 / 1000.0, 60},
    qvpump::infusion_rate{8.473519 / 1000.0, 60},
    qvpump::infusion_rate{8.478741 / 1000.0, 60},
    qvpump::infusion_rate{8.483961 / 1000.0, 60},
    qvpump::infusion_rate{8.489182 / 1000.0, 60},
    qvpump::infusion_rate{8.494404 / 1000.0, 60},
    qvpump::infusion_rate{8.499624 / 1000.0, 60},
    qvpump::infusion_rate{8.504866 / 1000.0, 60},
    qvpump::infusion_rate{8.51031 / 1000.0, 60},
    qvpump::infusion_rate{8.515757 / 1000.0, 60},
    qvpump::infusion_rate{8.521227 / 1000.0, 60},
    qvpump::infusion_rate{8.526745 / 1000.0, 60},
    qvpump::infusion_rate{8.532263 / 1000.0, 60},
    qvpump::infusion_rate{8.537781 / 1000.0, 60},
    qvpump::infusion_rate{8.5433 / 1000.0, 60},
    qvpump::infusion_rate{8.548818 / 1000.0, 60},
    qvpump::infusion_rate{8.554336 / 1000.0, 60},
    qvpump::infusion_rate{8.559854 / 1000.0, 60},
    qvpump::infusion_rate{8.5653715 / 1000.0, 60},
    qvpump::infusion_rate{8.57089 / 1000.0, 60},
    qvpump::infusion_rate{8.576408 / 1000.0, 60},
    qvpump::infusion_rate{8.581926 / 1000.0, 60},
    qvpump::infusion_rate{8.587444 / 1000.0, 60},
    qvpump::infusion_rate{8.592962 / 1000.0, 60},
    qvpump::infusion_rate{8.59848 / 1000.0, 60},
    qvpump::infusion_rate{8.603998 / 1000.0, 60},
    qvpump::infusion_rate{8.609517 / 1000.0, 60},
    qvpump::infusion_rate{8.615035 / 1000.0, 60},
    qvpump::infusion_rate{8.620553 / 1000.0, 60},
    qvpump::infusion_rate{8.626072 / 1000.0, 60},
    qvpump::infusion_rate{8.63159 / 1000.0, 60},
    qvpump::infusion_rate{8.637108 / 1000.0, 60},
    qvpump::infusion_rate{8.642626 / 1000.0, 60},
    qvpump::infusion_rate{8.648144 / 1000.0, 60},
    qvpump::infusion_rate{8.653662 / 1000.0, 60},
    qvpump::infusion_rate{8.65918 / 1000.0, 60},
    qvpump::infusion_rate{8.664698 / 1000.0, 60},
    qvpump::infusion_rate{8.670216 / 1000.0, 60},
    qvpump::infusion_rate{8.675734 / 1000.0, 60},
    qvpump::infusion_rate{8.6812525 / 1000.0, 60},
    qvpump::infusion_rate{8.68677 / 1000.0, 60},
    qvpump::infusion_rate{8.692289 / 1000.0, 60},
    qvpump::infusion_rate{8.697807 / 1000.0, 60},
    qvpump::infusion_rate{8.703325 / 1000.0, 60},
    qvpump::infusion_rate{8.708843 / 1000.0, 60},
    qvpump::infusion_rate{8.714361 / 1000.0, 60},
    qvpump::infusion_rate{8.719879 / 1000.0, 60},
    qvpump::infusion_rate{8.725397 / 1000.0, 60},
    qvpump::infusion_rate{8.730915 / 1000.0, 60},
    qvpump::infusion_rate{8.736434 / 1000.0, 60},
    qvpump::infusion_rate{8.7419 / 1000.0, 60},
    qvpump::infusion_rate{8.747347 / 1000.0, 60},
    qvpump::infusion_rate{8.752791 / 1000.0, 60},
    qvpump::infusion_rate{8.758237 / 1000.0, 60},
    qvpump::infusion_rate{8.763682 / 1000.0, 60},
    qvpump::infusion_rate{8.769128 / 1000.0, 60},
    qvpump::infusion_rate{8.774573 / 1000.0, 60},
    qvpump::infusion_rate{8.780019 / 1000.0, 60},
    qvpump::infusion_rate{8.785465 / 1000.0, 60},
    qvpump::infusion_rate{8.790911 / 1000.0, 60},
    qvpump::infusion_rate{8.796356 / 1000.0, 60},
    qvpump::infusion_rate{8.801802 / 1000.0, 60},
    qvpump::infusion_rate{8.807247 / 1000.0, 60},
    qvpump::infusion_rate{8.812693 / 1000.0, 60},
    qvpump::infusion_rate{8.818138 / 1000.0, 60},
    qvpump::infusion_rate{8.823584 / 1000.0, 60},
    qvpump::infusion_rate{8.829029 / 1000.0, 60},
    qvpump::infusion_rate{8.834475 / 1000.0, 60},
    qvpump::infusion_rate{8.83992 / 1000.0, 60},
    qvpump::infusion_rate{8.8453665 / 1000.0, 60},
    qvpump::infusion_rate{8.850811 / 1000.0, 60},
    qvpump::infusion_rate{8.8562565 / 1000.0, 60},
    qvpump::infusion_rate{8.861702 / 1000.0, 60},
    qvpump::infusion_rate{8.867147 / 1000.0, 60},
    qvpump::infusion_rate{8.872594 / 1000.0, 60},
    qvpump::infusion_rate{8.878038 / 1000.0, 60},
    qvpump::infusion_rate{8.883485 / 1000.0, 60},
    qvpump::infusion_rate{8.888929 / 1000.0, 60},
    qvpump::infusion_rate{8.894376 / 1000.0, 60},
    qvpump::infusion_rate{8.899821 / 1000.0, 60},
    qvpump::infusion_rate{8.905267 / 1000.0, 60},
    qvpump::infusion_rate{8.910712 / 1000.0, 60},
    qvpump::infusion_rate{8.916158 / 1000.0, 60},
    qvpump::infusion_rate{8.921603 / 1000.0, 60},
    qvpump::infusion_rate{8.927049 / 1000.0, 60},
    qvpump::infusion_rate{8.932494 / 1000.0, 60},
    qvpump::infusion_rate{8.93794 / 1000.0, 60},
    qvpump::infusion_rate{8.943385 / 1000.0, 60},
    qvpump::infusion_rate{8.948831 / 1000.0, 60},
    qvpump::infusion_rate{8.954283 / 1000.0, 60},
    qvpump::infusion_rate{8.95981 / 1000.0, 60},
    qvpump::infusion_rate{8.965338 / 1000.0, 60},
    qvpump::infusion_rate{8.970865 / 1000.0, 60},
    qvpump::infusion_rate{8.976392 / 1000.0, 60},
    qvpump::infusion_rate{8.981919 / 1000.0, 60},
    qvpump::infusion_rate{8.987447 / 1000.0, 60},
    qvpump::infusion_rate{8.992974 / 1000.0, 60},
    qvpump::infusion_rate{8.998501 / 1000.0, 60},
    qvpump::infusion_rate{9.004028 / 1000.0, 60},
    qvpump::infusion_rate{9.009556 / 1000.0, 60},
    qvpump::infusion_rate{9.015083 / 1000.0, 60},
    qvpump::infusion_rate{9.020611 / 1000.0, 60},
    qvpump::infusion_rate{9.026138 / 1000.0, 60},
    qvpump::infusion_rate{9.031666 / 1000.0, 60},
    qvpump::infusion_rate{9.037193 / 1000.0, 60},
    qvpump::infusion_rate{9.042721 / 1000.0, 60},
    qvpump::infusion_rate{9.048248 / 1000.0, 60},
    qvpump::infusion_rate{9.053775 / 1000.0, 60},
    qvpump::infusion_rate{9.059302 / 1000.0, 60},
    qvpump::infusion_rate{9.06483 / 1000.0, 60},
    qvpump::infusion_rate{9.070357 / 1000.0, 60},
    qvpump::infusion_rate{9.075885 / 1000.0, 60},
    qvpump::infusion_rate{9.081412 / 1000.0, 60},
    qvpump::infusion_rate{9.086939 / 1000.0, 60},
    qvpump::infusion_rate{9.092466 / 1000.0, 60},
    qvpump::infusion_rate{9.097994 / 1000.0, 60},
    qvpump::infusion_rate{9.103521 / 1000.0, 60},
    qvpump::infusion_rate{9.109048 / 1000.0, 60},
    qvpump::infusion_rate{9.114575 / 1000.0, 60},
    qvpump::infusion_rate{9.120104 / 1000.0, 60},
    qvpump::infusion_rate{9.12563 / 1000.0, 60},
    qvpump::infusion_rate{9.131159 / 1000.0, 60},
    qvpump::infusion_rate{9.136458 / 1000.0, 60},
    qvpump::infusion_rate{9.141634 / 1000.0, 60},
    qvpump::infusion_rate{9.14681 / 1000.0, 60},
    qvpump::infusion_rate{9.151985 / 1000.0, 60},
    qvpump::infusion_rate{9.157162 / 1000.0, 60},
    qvpump::infusion_rate{9.162336 / 1000.0, 60},
    qvpump::infusion_rate{9.167512 / 1000.0, 60},
    qvpump::infusion_rate{9.1726885 / 1000.0, 60},
    qvpump::infusion_rate{9.177864 / 1000.0, 60},
    qvpump::infusion_rate{9.18304 / 1000.0, 60},
    qvpump::infusion_rate{9.188216 / 1000.0, 60},
    qvpump::infusion_rate{9.193391 / 1000.0, 60},
    qvpump::infusion_rate{9.198566 / 1000.0, 60},
    qvpump::infusion_rate{9.203742 / 1000.0, 60},
    qvpump::infusion_rate{9.208918 / 1000.0, 60},
    qvpump::infusion_rate{9.214094 / 1000.0, 60},
    qvpump::infusion_rate{9.21927 / 1000.0, 60},
    qvpump::infusion_rate{9.224446 / 1000.0, 60},
    qvpump::infusion_rate{9.229621 / 1000.0, 60},
    qvpump::infusion_rate{9.234797 / 1000.0, 60},
    qvpump::infusion_rate{9.239972 / 1000.0, 60},
    qvpump::infusion_rate{9.245149 / 1000.0, 60},
    qvpump::infusion_rate{9.250324 / 1000.0, 60},
    qvpump::infusion_rate{9.2555 / 1000.0, 60},
    qvpump::infusion_rate{9.260675 / 1000.0, 60},
    qvpump::infusion_rate{9.265851 / 1000.0, 60},
    qvpump::infusion_rate{9.271027 / 1000.0, 60},
    qvpump::infusion_rate{9.276203 / 1000.0, 60},
    qvpump::infusion_rate{9.281379 / 1000.0, 60},
    qvpump::infusion_rate{9.286554 / 1000.0, 60},
    qvpump::infusion_rate{9.29173 / 1000.0, 60},
    qvpump::infusion_rate{9.2969055 / 1000.0, 60},
    qvpump::infusion_rate{9.302081 / 1000.0, 60},
    qvpump::infusion_rate{9.307257 / 1000.0, 60},
    qvpump::infusion_rate{9.312433 / 1000.0, 60},
    qvpump::infusion_rate{9.317608 / 1000.0, 60},
    qvpump::infusion_rate{9.322783 / 1000.0, 60},
    qvpump::infusion_rate{9.32796 / 1000.0, 60},
    qvpump::infusion_rate{9.333136 / 1000.0, 60},
    qvpump::infusion_rate{9.338311 / 1000.0, 60},
    qvpump::infusion_rate{9.343487 / 1000.0, 60},
    qvpump::infusion_rate{9.348662 / 1000.0, 60},
    qvpump::infusion_rate{9.353838 / 1000.0, 60},
    qvpump::infusion_rate{9.359014 / 1000.0, 60},
    qvpump::infusion_rate{9.364189 / 1000.0, 60},
    qvpump::infusion_rate{9.369366 / 1000.0, 60},
    qvpump::infusion_rate{9.374541 / 1000.0, 60},
    qvpump::infusion_rate{9.379717 / 1000.0, 60},
    qvpump::infusion_rate{9.384892 / 1000.0, 60},
    qvpump::infusion_rate{9.390068 / 1000.0, 60},
    qvpump::infusion_rate{9.395244 / 1000.0, 60},
    qvpump::infusion_rate{9.400419 / 1000.0, 60},
    qvpump::infusion_rate{9.405596 / 1000.0, 60},
    qvpump::infusion_rate{9.410771 / 1000.0, 60},
    qvpump::infusion_rate{9.415947 / 1000.0, 60},
    qvpump::infusion_rate{9.421123 / 1000.0, 60},
    qvpump::infusion_rate{9.426298 / 1000.0, 60},
    qvpump::infusion_rate{9.431474 / 1000.0, 60},
    qvpump::infusion_rate{9.436649 / 1000.0, 60},
    qvpump::infusion_rate{9.441826 / 1000.0, 60},
    qvpump::infusion_rate{9.447001 / 1000.0, 60},
    qvpump::infusion_rate{9.452177 / 1000.0, 60},
    qvpump::infusion_rate{9.457353 / 1000.0, 60},
    qvpump::infusion_rate{9.462528 / 1000.0, 60},
    qvpump::infusion_rate{9.467704 / 1000.0, 60},
    qvpump::infusion_rate{9.47288 / 1000.0, 60},
    qvpump::infusion_rate{9.478055 / 1000.0, 60},
    qvpump::infusion_rate{9.483232 / 1000.0, 60},
    qvpump::infusion_rate{9.488407 / 1000.0, 60},
    qvpump::infusion_rate{9.493583 / 1000.0, 60},
    qvpump::infusion_rate{9.498758 / 1000.0, 60},
    qvpump::infusion_rate{9.503935 / 1000.0, 60},
    qvpump::infusion_rate{9.5091095 / 1000.0, 60},
    qvpump::infusion_rate{9.514285 / 1000.0, 60},
    qvpump::infusion_rate{9.519461 / 1000.0, 60},
    qvpump::infusion_rate{9.524636 / 1000.0, 60},
    qvpump::infusion_rate{9.529812 / 1000.0, 60},
    qvpump::infusion_rate{9.534988 / 1000.0, 60},
    qvpump::infusion_rate{9.540164 / 1000.0, 60},
    qvpump::infusion_rate{9.54534 / 1000.0, 60},
    qvpump::infusion_rate{9.550515 / 1000.0, 60},
    qvpump::infusion_rate{9.555691 / 1000.0, 60},
    qvpump::infusion_rate{9.560867 / 1000.0, 60},
    qvpump::infusion_rate{9.566043 / 1000.0, 60},
    qvpump::infusion_rate{9.5712185 / 1000.0, 60},
    qvpump::infusion_rate{9.576394 / 1000.0, 60},
    qvpump::infusion_rate{9.58157 / 1000.0, 60},
    qvpump::infusion_rate{9.586745 / 1000.0, 60},
    qvpump::infusion_rate{9.591921 / 1000.0, 60},
    qvpump::infusion_rate{9.597097 / 1000.0, 60},
    qvpump::infusion_rate{9.602273 / 1000.0, 60},
    qvpump::infusion_rate{9.607449 / 1000.0, 60},
    qvpump::infusion_rate{9.612624 / 1000.0, 60},
    qvpump::infusion_rate{9.6178 / 1000.0, 60},
    qvpump::infusion_rate{9.622975 / 1000.0, 60},
    qvpump::infusion_rate{9.628151 / 1000.0, 60},
    qvpump::infusion_rate{9.633327 / 1000.0, 60},
    qvpump::infusion_rate{9.638502 / 1000.0, 60},
    qvpump::infusion_rate{9.643678 / 1000.0, 60},
    qvpump::infusion_rate{9.648853 / 1000.0, 60},
    qvpump::infusion_rate{9.65403 / 1000.0, 60},
    qvpump::infusion_rate{9.659205 / 1000.0, 60},
    qvpump::infusion_rate{9.664381 / 1000.0, 60},
    qvpump::infusion_rate{9.669558 / 1000.0, 60},
    qvpump::infusion_rate{9.674733 / 1000.0, 60},
    qvpump::infusion_rate{9.679909 / 1000.0, 60},
    qvpump::infusion_rate{9.685084 / 1000.0, 60},
    qvpump::infusion_rate{9.69026 / 1000.0, 60},
    qvpump::infusion_rate{9.695436 / 1000.0, 60},
    qvpump::infusion_rate{9.700611 / 1000.0, 60},
    qvpump::infusion_rate{9.705787 / 1000.0, 60},
    qvpump::infusion_rate{9.710962 / 1000.0, 60},
    qvpump::infusion_rate{9.716138 / 1000.0, 60},
    qvpump::infusion_rate{9.721313 / 1000.0, 60},
    qvpump::infusion_rate{9.72649 / 1000.0, 60},
    qvpump::infusion_rate{9.731666 / 1000.0, 60},
    qvpump::infusion_rate{9.736856 / 1000.0, 60},
    qvpump::infusion_rate{9.742442 / 1000.0, 60},
    qvpump::infusion_rate{9.748028 / 1000.0, 60},
    qvpump::infusion_rate{9.753613 / 1000.0, 60},
    qvpump::infusion_rate{9.759198 / 1000.0, 60},
    qvpump::infusion_rate{9.764784 / 1000.0, 60},
    qvpump::infusion_rate{9.7703705 / 1000.0, 60},
    qvpump::infusion_rate{9.775956 / 1000.0, 60},
    qvpump::infusion_rate{9.781542 / 1000.0, 60},
    qvpump::infusion_rate{9.7871275 / 1000.0, 60},
    qvpump::infusion_rate{9.792713 / 1000.0, 60},
    qvpump::infusion_rate{9.798299 / 1000.0, 60},
    qvpump::infusion_rate{9.8038845 / 1000.0, 60},
    qvpump::infusion_rate{9.80947 / 1000.0, 60},
    qvpump::infusion_rate{9.815056 / 1000.0, 60},
    qvpump::infusion_rate{9.8206415 / 1000.0, 60},
    qvpump::infusion_rate{9.826226 / 1000.0, 60},
    qvpump::infusion_rate{9.831812 / 1000.0, 60},
    qvpump::infusion_rate{9.837398 / 1000.0, 60},
    qvpump::infusion_rate{9.842983 / 1000.0, 60},
    qvpump::infusion_rate{9.848569 / 1000.0, 60},
    qvpump::infusion_rate{9.854155 / 1000.0, 60},
    qvpump::infusion_rate{9.85974 / 1000.0, 60},
    qvpump::infusion_rate{9.865326 / 1000.0, 60},
    qvpump::infusion_rate{9.870912 / 1000.0, 60},
    qvpump::infusion_rate{9.876497 / 1000.0, 60},
    qvpump::infusion_rate{9.882083 / 1000.0, 60},
    qvpump::infusion_rate{9.88767 / 1000.0, 60},
    qvpump::infusion_rate{9.89306 / 1000.0, 60},
    qvpump::infusion_rate{9.89827 / 1000.0, 60},
    qvpump::infusion_rate{9.903481 / 1000.0, 60},
    qvpump::infusion_rate{9.908691 / 1000.0, 60},
    qvpump::infusion_rate{9.913902 / 1000.0, 60},
    qvpump::infusion_rate{9.919113 / 1000.0, 60},
    qvpump::infusion_rate{9.924324 / 1000.0, 60},
    qvpump::infusion_rate{9.929535 / 1000.0, 60},
    qvpump::infusion_rate{9.934745 / 1000.0, 60},
    qvpump::infusion_rate{9.939956 / 1000.0, 60},
    qvpump::infusion_rate{9.945167 / 1000.0, 60},
    qvpump::infusion_rate{9.950377 / 1000.0, 60},
    qvpump::infusion_rate{9.955588 / 1000.0, 60},
    qvpump::infusion_rate{9.960799 / 1000.0, 60},
    qvpump::infusion_rate{9.96601 / 1000.0, 60},
    qvpump::infusion_rate{9.971221 / 1000.0, 60},
    qvpump::infusion_rate{9.976432 / 1000.0, 60},
    qvpump::infusion_rate{9.981643 / 1000.0, 60},
    qvpump::infusion_rate{9.986853 / 1000.0, 60},
    qvpump::infusion_rate{9.992064 / 1000.0, 60},
    qvpump::infusion_rate{9.997275 / 1000.0, 60},
    qvpump::infusion_rate{10.002486 / 1000.0, 60},
    qvpump::infusion_rate{10.007697 / 1000.0, 60},
    qvpump::infusion_rate{10.012907 / 1000.0, 60},
    qvpump::infusion_rate{10.018118 / 1000.0, 60},
    qvpump::infusion_rate{10.023329 / 1000.0, 60},
    qvpump::infusion_rate{10.02854 / 1000.0, 60},
    qvpump::infusion_rate{10.033751 / 1000.0, 60},
    qvpump::infusion_rate{10.038961 / 1000.0, 60},
    qvpump::infusion_rate{10.044172 / 1000.0, 60},
    qvpump::infusion_rate{10.049383 / 1000.0, 60},
    qvpump::infusion_rate{10.054594 / 1000.0, 60},
    qvpump::infusion_rate{10.059805 / 1000.0, 60},
    qvpump::infusion_rate{10.065015 / 1000.0, 60},
    qvpump::infusion_rate{10.070226 / 1000.0, 60},
    qvpump::infusion_rate{10.075437 / 1000.0, 60},
    qvpump::infusion_rate{10.080647 / 1000.0, 60},
    qvpump::infusion_rate{10.085857 / 1000.0, 60},
    qvpump::infusion_rate{10.091068 / 1000.0, 60},
    qvpump::infusion_rate{10.09628 / 1000.0, 60},
    qvpump::infusion_rate{10.101491 / 1000.0, 60},
    qvpump::infusion_rate{10.106702 / 1000.0, 60},
    qvpump::infusion_rate{10.111913 / 1000.0, 60},
    qvpump::infusion_rate{10.117124 / 1000.0, 60},
    qvpump::infusion_rate{10.1223345 / 1000.0, 60},
    qvpump::infusion_rate{10.127545 / 1000.0, 60},
    qvpump::infusion_rate{10.132756 / 1000.0, 60},
    qvpump::infusion_rate{10.137967 / 1000.0, 60},
    qvpump::infusion_rate{10.143177 / 1000.0, 60},
    qvpump::infusion_rate{10.148388 / 1000.0, 60},
    qvpump::infusion_rate{10.153599 / 1000.0, 60},
    qvpump::infusion_rate{10.15881 / 1000.0, 60},
    qvpump::infusion_rate{10.164021 / 1000.0, 60},
    qvpump::infusion_rate{10.169231 / 1000.0, 60},
    qvpump::infusion_rate{10.174442 / 1000.0, 60},
    qvpump::infusion_rate{10.179653 / 1000.0, 60},
    qvpump::infusion_rate{10.184864 / 1000.0, 60},
    qvpump::infusion_rate{10.190074 / 1000.0, 60},
    qvpump::infusion_rate{10.195285 / 1000.0, 60},
    qvpump::infusion_rate{10.200497 / 1000.0, 60},
    qvpump::infusion_rate{10.205708 / 1000.0, 60},
    qvpump::infusion_rate{10.210918 / 1000.0, 60},
    qvpump::infusion_rate{10.216128 / 1000.0, 60},
    qvpump::infusion_rate{10.221339 / 1000.0, 60},
    qvpump::infusion_rate{10.22655 / 1000.0, 60},
    qvpump::infusion_rate{10.231761 / 1000.0, 60},
    qvpump::infusion_rate{10.236972 / 1000.0, 60},
    qvpump::infusion_rate{10.242183 / 1000.0, 60},
    qvpump::infusion_rate{10.247394 / 1000.0, 60},
    qvpump::infusion_rate{10.2526045 / 1000.0, 60},
    qvpump::infusion_rate{10.257815 / 1000.0, 60},
    qvpump::infusion_rate{10.263026 / 1000.0, 60},
    qvpump::infusion_rate{10.268237 / 1000.0, 60},
    qvpump::infusion_rate{10.273448 / 1000.0, 60},
    qvpump::infusion_rate{10.278659 / 1000.0, 60},
    qvpump::infusion_rate{10.28387 / 1000.0, 60},
    qvpump::infusion_rate{10.28908 / 1000.0, 60},
    qvpump::infusion_rate{10.294291 / 1000.0, 60},
    qvpump::infusion_rate{10.299501 / 1000.0, 60},
    qvpump::infusion_rate{10.304723 / 1000.0, 60},
    qvpump::infusion_rate{10.309973 / 1000.0, 60},
    qvpump::infusion_rate{10.315223 / 1000.0, 60},
    qvpump::infusion_rate{10.320473 / 1000.0, 60},
    qvpump::infusion_rate{10.325723 / 1000.0, 60},
    qvpump::infusion_rate{10.330973 / 1000.0, 60},
    qvpump::infusion_rate{10.336223 / 1000.0, 60},
    qvpump::infusion_rate{10.341473 / 1000.0, 60},
    qvpump::infusion_rate{10.346723 / 1000.0, 60},
    qvpump::infusion_rate{10.351972 / 1000.0, 60},
    qvpump::infusion_rate{10.357223 / 1000.0, 60},
    qvpump::infusion_rate{10.362473 / 1000.0, 60},
    qvpump::infusion_rate{10.367722 / 1000.0, 60},
    qvpump::infusion_rate{10.372972 / 1000.0, 60},
    qvpump::infusion_rate{10.378222 / 1000.0, 60},
    qvpump::infusion_rate{10.383472 / 1000.0, 60},
    qvpump::infusion_rate{10.388721 / 1000.0, 60},
    qvpump::infusion_rate{10.393971 / 1000.0, 60},
    qvpump::infusion_rate{10.399222 / 1000.0, 60},
    qvpump::infusion_rate{10.404471 / 1000.0, 60},
    qvpump::infusion_rate{10.409722 / 1000.0, 60},
    qvpump::infusion_rate{10.414972 / 1000.0, 60},
    qvpump::infusion_rate{10.420222 / 1000.0, 60},
    qvpump::infusion_rate{10.425472 / 1000.0, 60},
    qvpump::infusion_rate{10.430722 / 1000.0, 60},
    qvpump::infusion_rate{10.435971 / 1000.0, 60},
    qvpump::infusion_rate{10.441222 / 1000.0, 60},
    qvpump::infusion_rate{10.446472 / 1000.0, 60},
    qvpump::infusion_rate{10.451721 / 1000.0, 60},
    qvpump::infusion_rate{10.456971 / 1000.0, 60},
    qvpump::infusion_rate{10.462222 / 1000.0, 60},
    qvpump::infusion_rate{10.467472 / 1000.0, 60},
    qvpump::infusion_rate{10.472721 / 1000.0, 60},
    qvpump::infusion_rate{10.477971 / 1000.0, 60},
    qvpump::infusion_rate{10.483222 / 1000.0, 60},
    qvpump::infusion_rate{10.488471 / 1000.0, 60},
    qvpump::infusion_rate{10.493721 / 1000.0, 60},
    qvpump::infusion_rate{10.498971 / 1000.0, 60},
    qvpump::infusion_rate{10.504221 / 1000.0, 60},
    qvpump::infusion_rate{10.509471 / 1000.0, 60},
    qvpump::infusion_rate{10.514722 / 1000.0, 60},
    qvpump::infusion_rate{10.519971 / 1000.0, 60},
    qvpump::infusion_rate{10.525222 / 1000.0, 60},
    qvpump::infusion_rate{10.530472 / 1000.0, 60},
    qvpump::infusion_rate{10.535721 / 1000.0, 60},
    qvpump::infusion_rate{10.540971 / 1000.0, 60},
    qvpump::infusion_rate{10.546222 / 1000.0, 60},
    qvpump::infusion_rate{10.551471 / 1000.0, 60},
    qvpump::infusion_rate{10.556721 / 1000.0, 60},
    qvpump::infusion_rate{10.561971 / 1000.0, 60},
    qvpump::infusion_rate{10.567222 / 1000.0, 60},
    qvpump::infusion_rate{10.572471 / 1000.0, 60},
    qvpump::infusion_rate{10.577721 / 1000.0, 60},
    qvpump::infusion_rate{10.582972 / 1000.0, 60},
    qvpump::infusion_rate{10.588221 / 1000.0, 60},
    qvpump::infusion_rate{10.593471 / 1000.0, 60},
    qvpump::infusion_rate{10.598721 / 1000.0, 60},
    qvpump::infusion_rate{10.603971 / 1000.0, 60},
    qvpump::infusion_rate{10.6092205 / 1000.0, 60},
    qvpump::infusion_rate{10.6144705 / 1000.0, 60},
    qvpump::infusion_rate{10.61972 / 1000.0, 60},
    qvpump::infusion_rate{10.624971 / 1000.0, 60},
    qvpump::infusion_rate{10.630221 / 1000.0, 60},
    qvpump::infusion_rate{10.63547 / 1000.0, 60},
    qvpump::infusion_rate{10.64072 / 1000.0, 60},
    qvpump::infusion_rate{10.645971 / 1000.0, 60},
    qvpump::infusion_rate{10.651221 / 1000.0, 60},
    qvpump::infusion_rate{10.65647 / 1000.0, 60},
    qvpump::infusion_rate{10.66172 / 1000.0, 60},
    qvpump::infusion_rate{10.666971 / 1000.0, 60},
    qvpump::infusion_rate{10.67222 / 1000.0, 60},
    qvpump::infusion_rate{10.67747 / 1000.0, 60},
    qvpump::infusion_rate{10.68272 / 1000.0, 60},
    qvpump::infusion_rate{10.68797 / 1000.0, 60},
    qvpump::infusion_rate{10.69322 / 1000.0, 60},
    qvpump::infusion_rate{10.69847 / 1000.0, 60},
    qvpump::infusion_rate{10.70372 / 1000.0, 60},
    qvpump::infusion_rate{10.70897 / 1000.0, 60},
    qvpump::infusion_rate{10.71422 / 1000.0, 60},
    qvpump::infusion_rate{10.71947 / 1000.0, 60},
    qvpump::infusion_rate{10.724643 / 1000.0, 60},
    qvpump::infusion_rate{10.7298155 / 1000.0, 60},
    qvpump::infusion_rate{10.734986 / 1000.0, 60},
    qvpump::infusion_rate{10.740158 / 1000.0, 60},
    qvpump::infusion_rate{10.74533 / 1000.0, 60},
    qvpump::infusion_rate{10.750501 / 1000.0, 60},
    qvpump::infusion_rate{10.755672 / 1000.0, 60},
    qvpump::infusion_rate{10.760844 / 1000.0, 60},
    qvpump::infusion_rate{10.766016 / 1000.0, 60},
    qvpump::infusion_rate{10.771188 / 1000.0, 60},
    qvpump::infusion_rate{10.776359 / 1000.0, 60},
    qvpump::infusion_rate{10.78153 / 1000.0, 60},
    qvpump::infusion_rate{10.786702 / 1000.0, 60},
    qvpump::infusion_rate{10.791874 / 1000.0, 60},
    qvpump::infusion_rate{10.797046 / 1000.0, 60},
    qvpump::infusion_rate{10.802217 / 1000.0, 60},
    qvpump::infusion_rate{10.807388 / 1000.0, 60},
    qvpump::infusion_rate{10.81256 / 1000.0, 60},
    qvpump::infusion_rate{10.817732 / 1000.0, 60},
    qvpump::infusion_rate{10.822904 / 1000.0, 60},
    qvpump::infusion_rate{10.828075 / 1000.0, 60},
    qvpump::infusion_rate{10.833247 / 1000.0, 60},
    qvpump::infusion_rate{10.838419 / 1000.0, 60},
    qvpump::infusion_rate{10.843591 / 1000.0, 60},
    qvpump::infusion_rate{10.8487625 / 1000.0, 60},
    qvpump::infusion_rate{10.853933 / 1000.0, 60},
    qvpump::infusion_rate{10.859105 / 1000.0, 60},
    qvpump::infusion_rate{10.864277 / 1000.0, 60},
    qvpump::infusion_rate{10.869448 / 1000.0, 60},
    qvpump::infusion_rate{10.87462 / 1000.0, 60},
    qvpump::infusion_rate{10.879791 / 1000.0, 60},
    qvpump::infusion_rate{10.884962 / 1000.0, 60},
    qvpump::infusion_rate{10.890135 / 1000.0, 60},
    qvpump::infusion_rate{10.895306 / 1000.0, 60},
    qvpump::infusion_rate{10.900478 / 1000.0, 60},
    qvpump::infusion_rate{10.90565 / 1000.0, 60},
    qvpump::infusion_rate{10.91082 / 1000.0, 60},
    qvpump::infusion_rate{10.915992 / 1000.0, 60},
    qvpump::infusion_rate{10.921164 / 1000.0, 60},
    qvpump::infusion_rate{10.926363 / 1000.0, 60},
    qvpump::infusion_rate{10.931614 / 1000.0, 60},
    qvpump::infusion_rate{10.936864 / 1000.0, 60},
    qvpump::infusion_rate{10.942114 / 1000.0, 60},
    qvpump::infusion_rate{10.947364 / 1000.0, 60},
    qvpump::infusion_rate{10.952613 / 1000.0, 60},
    qvpump::infusion_rate{10.957863 / 1000.0, 60},
    qvpump::infusion_rate{10.963114 / 1000.0, 60},
    qvpump::infusion_rate{10.968364 / 1000.0, 60},
    qvpump::infusion_rate{10.973614 / 1000.0, 60},
    qvpump::infusion_rate{10.978864 / 1000.0, 60},
    qvpump::infusion_rate{10.984113 / 1000.0, 60},
    qvpump::infusion_rate{10.989363 / 1000.0, 60},
    qvpump::infusion_rate{10.994613 / 1000.0, 60},
    qvpump::infusion_rate{10.999863 / 1000.0, 60},
    qvpump::infusion_rate{11.005114 / 1000.0, 60},
    qvpump::infusion_rate{11.010364 / 1000.0, 60},
    qvpump::infusion_rate{11.015614 / 1000.0, 60},
    qvpump::infusion_rate{11.0208435 / 1000.0, 60},
    qvpump::infusion_rate{11.026072 / 1000.0, 60},
    qvpump::infusion_rate{11.031299 / 1000.0, 60},
    qvpump::infusion_rate{11.036529 / 1000.0, 60},
    qvpump::infusion_rate{11.041756 / 1000.0, 60},
    qvpump::infusion_rate{11.046984 / 1000.0, 60},
    qvpump::infusion_rate{11.052211 / 1000.0, 60},
    qvpump::infusion_rate{11.057439 / 1000.0, 60},
    qvpump::infusion_rate{11.062668 / 1000.0, 60},
    qvpump::infusion_rate{11.067896 / 1000.0, 60},
    qvpump::infusion_rate{11.073123 / 1000.0, 60},
    qvpump::infusion_rate{11.078351 / 1000.0, 60},
    qvpump::infusion_rate{11.083578 / 1000.0, 60},
    qvpump::infusion_rate{11.088806 / 1000.0, 60},
    qvpump::infusion_rate{11.094033 / 1000.0, 60},
    qvpump::infusion_rate{11.099261 / 1000.0, 60},
    qvpump::infusion_rate{11.10449 / 1000.0, 60},
    qvpump::infusion_rate{11.109718 / 1000.0, 60},
    qvpump::infusion_rate{11.114945 / 1000.0, 60},
    qvpump::infusion_rate{11.120173 / 1000.0, 60},
    qvpump::infusion_rate{11.125401 / 1000.0, 60},
    qvpump::infusion_rate{11.130629 / 1000.0, 60},
    qvpump::infusion_rate{11.135801 / 1000.0, 60},
    qvpump::infusion_rate{11.140951 / 1000.0, 60},
    qvpump::infusion_rate{11.146101 / 1000.0, 60},
    qvpump::infusion_rate{11.151251 / 1000.0, 60},
    qvpump::infusion_rate{11.156402 / 1000.0, 60},
    qvpump::infusion_rate{11.16155 / 1000.0, 60},
    qvpump::infusion_rate{11.1667 / 1000.0, 60},
    qvpump::infusion_rate{11.17185 / 1000.0, 60},
    qvpump::infusion_rate{11.177 / 1000.0, 60},
    qvpump::infusion_rate{11.182151 / 1000.0, 60},
    qvpump::infusion_rate{11.187299 / 1000.0, 60},
    qvpump::infusion_rate{11.192449 / 1000.0, 60},
    qvpump::infusion_rate{11.197599 / 1000.0, 60},
    qvpump::infusion_rate{11.202749 / 1000.0, 60},
    qvpump::infusion_rate{11.207899 / 1000.0, 60},
    qvpump::infusion_rate{11.213048 / 1000.0, 60},
    qvpump::infusion_rate{11.218198 / 1000.0, 60},
    qvpump::infusion_rate{11.223349 / 1000.0, 60},
    qvpump::infusion_rate{11.228498 / 1000.0, 60},
    qvpump::infusion_rate{11.233648 / 1000.0, 60},
    qvpump::infusion_rate{11.238797 / 1000.0, 60},
    qvpump::infusion_rate{11.243949 / 1000.0, 60},
    qvpump::infusion_rate{11.249099 / 1000.0, 60},
    qvpump::infusion_rate{11.254248 / 1000.0, 60},
    qvpump::infusion_rate{11.2593975 / 1000.0, 60},
    qvpump::infusion_rate{11.264547 / 1000.0, 60},
    qvpump::infusion_rate{11.269698 / 1000.0, 60},
    qvpump::infusion_rate{11.274848 / 1000.0, 60},
    qvpump::infusion_rate{11.279997 / 1000.0, 60},
    qvpump::infusion_rate{11.285147 / 1000.0, 60},
    qvpump::infusion_rate{11.290297 / 1000.0, 60},
    qvpump::infusion_rate{11.295446 / 1000.0, 60},
    qvpump::infusion_rate{11.300597 / 1000.0, 60},
    qvpump::infusion_rate{11.305745 / 1000.0, 60},
    qvpump::infusion_rate{11.310896 / 1000.0, 60},
    qvpump::infusion_rate{11.316046 / 1000.0, 60},
    qvpump::infusion_rate{11.321196 / 1000.0, 60},
    qvpump::infusion_rate{11.326346 / 1000.0, 60},
    qvpump::infusion_rate{11.331494 / 1000.0, 60},
    qvpump::infusion_rate{11.336651 / 1000.0, 60},
    qvpump::infusion_rate{11.341879 / 1000.0, 60},
    qvpump::infusion_rate{11.347108 / 1000.0, 60},
    qvpump::infusion_rate{11.352335 / 1000.0, 60},
    qvpump::infusion_rate{11.357563 / 1000.0, 60},
    qvpump::infusion_rate{11.362791 / 1000.0, 60},
    qvpump::infusion_rate{11.36802 / 1000.0, 60},
    qvpump::infusion_rate{11.373247 / 1000.0, 60},
    qvpump::infusion_rate{11.378475 / 1000.0, 60},
    qvpump::infusion_rate{11.383703 / 1000.0, 60},
    qvpump::infusion_rate{11.38893 / 1000.0, 60},
    qvpump::infusion_rate{11.394158 / 1000.0, 60},
    qvpump::infusion_rate{11.399385 / 1000.0, 60},
    qvpump::infusion_rate{11.404615 / 1000.0, 60},
    qvpump::infusion_rate{11.4098425 / 1000.0, 60},
    qvpump::infusion_rate{11.415071 / 1000.0, 60},
    qvpump::infusion_rate{11.420298 / 1000.0, 60},
    qvpump::infusion_rate{11.425526 / 1000.0, 60},
    qvpump::infusion_rate{11.430753 / 1000.0, 60},
    qvpump::infusion_rate{11.435981 / 1000.0, 60},
    qvpump::infusion_rate{11.44121 / 1000.0, 60},
    qvpump::infusion_rate{11.446438 / 1000.0, 60},
    qvpump::infusion_rate{11.451665 / 1000.0, 60},
    qvpump::infusion_rate{11.456893 / 1000.0, 60},
    qvpump::infusion_rate{11.462122 / 1000.0, 60},
    qvpump::infusion_rate{11.46735 / 1000.0, 60},
    qvpump::infusion_rate{11.472577 / 1000.0, 60},
    qvpump::infusion_rate{11.477805 / 1000.0, 60},
    qvpump::infusion_rate{11.483032 / 1000.0, 60},
    qvpump::infusion_rate{11.48826 / 1000.0, 60},
    qvpump::infusion_rate{11.493487 / 1000.0, 60},
    qvpump::infusion_rate{11.498717 / 1000.0, 60},
    qvpump::infusion_rate{11.503944 / 1000.0, 60},
    qvpump::infusion_rate{11.509172 / 1000.0, 60},
    qvpump::infusion_rate{11.5144 / 1000.0, 60},
    qvpump::infusion_rate{11.519628 / 1000.0, 60},
    qvpump::infusion_rate{11.524855 / 1000.0, 60},
    qvpump::infusion_rate{11.530083 / 1000.0, 60},
    qvpump::infusion_rate{11.535312 / 1000.0, 60},
    qvpump::infusion_rate{11.54054 / 1000.0, 60},
    qvpump::infusion_rate{11.5457325 / 1000.0, 60},
    qvpump::infusion_rate{11.550882 / 1000.0, 60},
    qvpump::infusion_rate{11.556032 / 1000.0, 60},
    qvpump::infusion_rate{11.561183 / 1000.0, 60},
    qvpump::infusion_rate{11.566331 / 1000.0, 60},
    qvpump::infusion_rate{11.571482 / 1000.0, 60},
    qvpump::infusion_rate{11.576632 / 1000.0, 60},
    qvpump::infusion_rate{11.581781 / 1000.0, 60},
    qvpump::infusion_rate{11.586932 / 1000.0, 60},
    qvpump::infusion_rate{11.59208 / 1000.0, 60},
    qvpump::infusion_rate{11.597231 / 1000.0, 60},
    qvpump::infusion_rate{11.602381 / 1000.0, 60},
    qvpump::infusion_rate{11.607531 / 1000.0, 60},
    qvpump::infusion_rate{11.61268 / 1000.0, 60},
    qvpump::infusion_rate{11.617829 / 1000.0, 60},
    qvpump::infusion_rate{11.622979 / 1000.0, 60},
    qvpump::infusion_rate{11.62813 / 1000.0, 60},
    qvpump::infusion_rate{11.63328 / 1000.0, 60},
    qvpump::infusion_rate{11.63843 / 1000.0, 60},
    qvpump::infusion_rate{11.643579 / 1000.0, 60},
    qvpump::infusion_rate{11.648728 / 1000.0, 60},
    qvpump::infusion_rate{11.653879 / 1000.0, 60},
    qvpump::infusion_rate{11.659029 / 1000.0, 60},
    qvpump::infusion_rate{11.664179 / 1000.0, 60},
    qvpump::infusion_rate{11.669329 / 1000.0, 60},
    qvpump::infusion_rate{11.6744795 / 1000.0, 60},
    qvpump::infusion_rate{11.679629 / 1000.0, 60},
    qvpump::infusion_rate{11.684778 / 1000.0, 60},
    qvpump::infusion_rate{11.689928 / 1000.0, 60},
    qvpump::infusion_rate{11.695078 / 1000.0, 60},
    qvpump::infusion_rate{11.700228 / 1000.0, 60},
    qvpump::infusion_rate{11.705379 / 1000.0, 60},
    qvpump::infusion_rate{11.710526 / 1000.0, 60},
    qvpump::infusion_rate{11.715677 / 1000.0, 60},
    qvpump::infusion_rate{11.720827 / 1000.0, 60},
    qvpump::infusion_rate{11.725977 / 1000.0, 60},
    qvpump::infusion_rate{11.731128 / 1000.0, 60},
    qvpump::infusion_rate{11.736276 / 1000.0, 60},
    qvpump::infusion_rate{11.741426 / 1000.0, 60},
    qvpump::infusion_rate{11.746576 / 1000.0, 60},
    qvpump::infusion_rate{11.751789 / 1000.0, 60},
    qvpump::infusion_rate{11.757017 / 1000.0, 60},
    qvpump::infusion_rate{11.762246 / 1000.0, 60},
    qvpump::infusion_rate{11.767474 / 1000.0, 60},
    qvpump::infusion_rate{11.772701 / 1000.0, 60},
    qvpump::infusion_rate{11.777929 / 1000.0, 60},
    qvpump::infusion_rate{11.783157 / 1000.0, 60},
    qvpump::infusion_rate{11.788384 / 1000.0, 60},
    qvpump::infusion_rate{11.793613 / 1000.0, 60},
    qvpump::infusion_rate{11.798841 / 1000.0, 60},
    qvpump::infusion_rate{11.8040695 / 1000.0, 60},
    qvpump::infusion_rate{11.809297 / 1000.0, 60},
    qvpump::infusion_rate{11.814525 / 1000.0, 60},
    qvpump::infusion_rate{11.819752 / 1000.0, 60},
    qvpump::infusion_rate{11.82498 / 1000.0, 60},
    qvpump::infusion_rate{11.830207 / 1000.0, 60},
    qvpump::infusion_rate{11.835437 / 1000.0, 60},
    qvpump::infusion_rate{11.840664 / 1000.0, 60},
    qvpump::infusion_rate{11.845892 / 1000.0, 60},
    qvpump::infusion_rate{11.851119 / 1000.0, 60},
    qvpump::infusion_rate{11.856347 / 1000.0, 60},
    qvpump::infusion_rate{11.861574 / 1000.0, 60},
    qvpump::infusion_rate{11.866804 / 1000.0, 60},
    qvpump::infusion_rate{11.872031 / 1000.0, 60},
    qvpump::infusion_rate{11.877259 / 1000.0, 60},
    qvpump::infusion_rate{11.882486 / 1000.0, 60},
    qvpump::infusion_rate{11.887714 / 1000.0, 60},
    qvpump::infusion_rate{11.892941 / 1000.0, 60},
    qvpump::infusion_rate{11.898171 / 1000.0, 60},
    qvpump::infusion_rate{11.9033985 / 1000.0, 60},
    qvpump::infusion_rate{11.908627 / 1000.0, 60},
    qvpump::infusion_rate{11.913854 / 1000.0, 60},
    qvpump::infusion_rate{11.919082 / 1000.0, 60},
    qvpump::infusion_rate{11.924309 / 1000.0, 60},
    qvpump::infusion_rate{11.929537 / 1000.0, 60},
    qvpump::infusion_rate{11.934765 / 1000.0, 60},
    qvpump::infusion_rate{11.939994 / 1000.0, 60},
    qvpump::infusion_rate{11.945221 / 1000.0, 60},
    qvpump::infusion_rate{11.950449 / 1000.0, 60},
    qvpump::infusion_rate{11.95567 / 1000.0, 60},
    qvpump::infusion_rate{11.960858 / 1000.0, 60},
    qvpump::infusion_rate{11.966046 / 1000.0, 60},
    qvpump::infusion_rate{11.971236 / 1000.0, 60},
    qvpump::infusion_rate{11.976426 / 1000.0, 60},
    qvpump::infusion_rate{11.981614 / 1000.0, 60},
    qvpump::infusion_rate{11.986803 / 1000.0, 60},
    qvpump::infusion_rate{11.991992 / 1000.0, 60},
    qvpump::infusion_rate{11.997181 / 1000.0, 60},
    qvpump::infusion_rate{12.002369 / 1000.0, 60},
    qvpump::infusion_rate{12.007559 / 1000.0, 60},
    qvpump::infusion_rate{12.012747 / 1000.0, 60},
    qvpump::infusion_rate{12.017935 / 1000.0, 60},
    qvpump::infusion_rate{12.023125 / 1000.0, 60},
    qvpump::infusion_rate{12.028313 / 1000.0, 60},
    qvpump::infusion_rate{12.033503 / 1000.0, 60},
    qvpump::infusion_rate{12.038691 / 1000.0, 60},
    qvpump::infusion_rate{12.04388 / 1000.0, 60},
    qvpump::infusion_rate{12.049068 / 1000.0, 60},
    qvpump::infusion_rate{12.054258 / 1000.0, 60},
    qvpump::infusion_rate{12.059446 / 1000.0, 60},
    qvpump::infusion_rate{12.064636 / 1000.0, 60},
    qvpump::infusion_rate{12.069824 / 1000.0, 60},
    qvpump::infusion_rate{12.075014 / 1000.0, 60},
    qvpump::infusion_rate{12.080202 / 1000.0, 60},
    qvpump::infusion_rate{12.085391 / 1000.0, 60},
    qvpump::infusion_rate{12.090579 / 1000.0, 60},
    qvpump::infusion_rate{12.095769 / 1000.0, 60},
    qvpump::infusion_rate{12.100957 / 1000.0, 60},
    qvpump::infusion_rate{12.106147 / 1000.0, 60},
    qvpump::infusion_rate{12.111335 / 1000.0, 60},
    qvpump::infusion_rate{12.116525 / 1000.0, 60},
    qvpump::infusion_rate{12.121713 / 1000.0, 60},
    qvpump::infusion_rate{12.126901 / 1000.0, 60},
    qvpump::infusion_rate{12.132091 / 1000.0, 60},
    qvpump::infusion_rate{12.137279 / 1000.0, 60},
    qvpump::infusion_rate{12.142468 / 1000.0, 60},
    qvpump::infusion_rate{12.147656 / 1000.0, 60},
    qvpump::infusion_rate{12.152846 / 1000.0, 60},
    qvpump::infusion_rate{12.158034 / 1000.0, 60},
    qvpump::infusion_rate{12.163223 / 1000.0, 60},
    qvpump::infusion_rate{12.168412 / 1000.0, 60},
    qvpump::infusion_rate{12.173601 / 1000.0, 60},
    qvpump::infusion_rate{12.178791 / 1000.0, 60},
    qvpump::infusion_rate{12.183979 / 1000.0, 60},
    qvpump::infusion_rate{12.189167 / 1000.0, 60},
    qvpump::infusion_rate{12.194357 / 1000.0, 60},
    qvpump::infusion_rate{12.199545 / 1000.0, 60},
    qvpump::infusion_rate{12.204735 / 1000.0, 60},
    qvpump::infusion_rate{12.209923 / 1000.0, 60},
    qvpump::infusion_rate{12.215113 / 1000.0, 60},
    qvpump::infusion_rate{12.220301 / 1000.0, 60},
    qvpump::infusion_rate{12.225491 / 1000.0, 60},
    qvpump::infusion_rate{12.230679 / 1000.0, 60},
    qvpump::infusion_rate{12.235868 / 1000.0, 60},
    qvpump::infusion_rate{12.241056 / 1000.0, 60},
    qvpump::infusion_rate{12.246245 / 1000.0, 60},
    qvpump::infusion_rate{12.251434 / 1000.0, 60},
    qvpump::infusion_rate{12.256623 / 1000.0, 60},
    qvpump::infusion_rate{12.261811 / 1000.0, 60},
    qvpump::infusion_rate{12.267001 / 1000.0, 60},
    qvpump::infusion_rate{12.272189 / 1000.0, 60},
    qvpump::infusion_rate{12.277379 / 1000.0, 60},
    qvpump::infusion_rate{12.282569 / 1000.0, 60},
    qvpump::infusion_rate{12.287757 / 1000.0, 60},
    qvpump::infusion_rate{12.292947 / 1000.0, 60},
    qvpump::infusion_rate{12.298135 / 1000.0, 60},
    qvpump::infusion_rate{12.303323 / 1000.0, 60},
    qvpump::infusion_rate{12.308512 / 1000.0, 60},
    qvpump::infusion_rate{12.313701 / 1000.0, 60},
    qvpump::infusion_rate{12.318983 / 1000.0, 60},
    qvpump::infusion_rate{12.324316 / 1000.0, 60},
    qvpump::infusion_rate{12.329652 / 1000.0, 60},
    qvpump::infusion_rate{12.334985 / 1000.0, 60},
    qvpump::infusion_rate{12.340321 / 1000.0, 60},
    qvpump::infusion_rate{12.345654 / 1000.0, 60},
    qvpump::infusion_rate{12.350989 / 1000.0, 60},
    qvpump::infusion_rate{12.356322 / 1000.0, 60},
    qvpump::infusion_rate{12.361658 / 1000.0, 60},
    qvpump::infusion_rate{12.366991 / 1000.0, 60},
    qvpump::infusion_rate{12.372553 / 1000.0, 60},
    qvpump::infusion_rate{12.378134 / 1000.0, 60},
    qvpump::infusion_rate{12.383716 / 1000.0, 60},
    qvpump::infusion_rate{12.389298 / 1000.0, 60},
    qvpump::infusion_rate{12.39488 / 1000.0, 60},
    qvpump::infusion_rate{12.400463 / 1000.0, 60},
    qvpump::infusion_rate{12.406046 / 1000.0, 60},
    qvpump::infusion_rate{12.411626 / 1000.0, 60},
    qvpump::infusion_rate{12.417209 / 1000.0, 60},
    qvpump::infusion_rate{12.4227915 / 1000.0, 60},
    qvpump::infusion_rate{12.428373 / 1000.0, 60},
    qvpump::infusion_rate{12.433954 / 1000.0, 60},
    qvpump::infusion_rate{12.439537 / 1000.0, 60},
    qvpump::infusion_rate{12.445119 / 1000.0, 60},
    qvpump::infusion_rate{12.450702 / 1000.0, 60},
    qvpump::infusion_rate{12.456282 / 1000.0, 60},
    qvpump::infusion_rate{12.461864 / 1000.0, 60},
    qvpump::infusion_rate{12.467447 / 1000.0, 60},
    qvpump::infusion_rate{12.473029 / 1000.0, 60},
    qvpump::infusion_rate{12.47861 / 1000.0, 60},
    qvpump::infusion_rate{12.484193 / 1000.0, 60},
    qvpump::infusion_rate{12.489775 / 1000.0, 60},
    qvpump::infusion_rate{12.4953575 / 1000.0, 60},
    qvpump::infusion_rate{12.500938 / 1000.0, 60},
    qvpump::infusion_rate{12.506522 / 1000.0, 60},
    qvpump::infusion_rate{12.512103 / 1000.0, 60},
    qvpump::infusion_rate{12.517685 / 1000.0, 60},
    qvpump::infusion_rate{12.523268 / 1000.0, 60},
    qvpump::infusion_rate{12.52885 / 1000.0, 60},
    qvpump::infusion_rate{12.5344305 / 1000.0, 60},
    qvpump::infusion_rate{12.540013 / 1000.0, 60},
    qvpump::infusion_rate{12.545595 / 1000.0, 60},
    qvpump::infusion_rate{12.551178 / 1000.0, 60},
    qvpump::infusion_rate{12.556759 / 1000.0, 60},
    qvpump::infusion_rate{12.562341 / 1000.0, 60},
    qvpump::infusion_rate{12.567924 / 1000.0, 60},
    qvpump::infusion_rate{12.573505 / 1000.0, 60},
    qvpump::infusion_rate{12.579086 / 1000.0, 60},
    qvpump::infusion_rate{12.584669 / 1000.0, 60},
    qvpump::infusion_rate{12.590251 / 1000.0, 60},
    qvpump::infusion_rate{12.595834 / 1000.0, 60},
    qvpump::infusion_rate{12.601415 / 1000.0, 60},
    qvpump::infusion_rate{12.606997 / 1000.0, 60},
    qvpump::infusion_rate{12.612579 / 1000.0, 60},
    qvpump::infusion_rate{12.618162 / 1000.0, 60},
    qvpump::infusion_rate{12.623744 / 1000.0, 60},
    qvpump::infusion_rate{12.629327 / 1000.0, 60},
    qvpump::infusion_rate{12.634908 / 1000.0, 60},
    qvpump::infusion_rate{12.64049 / 1000.0, 60},
    qvpump::infusion_rate{12.646072 / 1000.0, 60},
    qvpump::infusion_rate{12.651653 / 1000.0, 60},
    qvpump::infusion_rate{12.657235 / 1000.0, 60},
    qvpump::infusion_rate{12.662818 / 1000.0, 60},
    qvpump::infusion_rate{12.6684 / 1000.0, 60},
    qvpump::infusion_rate{12.673981 / 1000.0, 60},
    qvpump::infusion_rate{12.6795635 / 1000.0, 60},
    qvpump::infusion_rate{12.685145 / 1000.0, 60},
    qvpump::infusion_rate{12.690728 / 1000.0, 60},
    qvpump::infusion_rate{12.696309 / 1000.0, 60},
    qvpump::infusion_rate{12.701891 / 1000.0, 60},
    qvpump::infusion_rate{12.707474 / 1000.0, 60},
    qvpump::infusion_rate{12.713056 / 1000.0, 60},
    qvpump::infusion_rate{12.7186365 / 1000.0, 60},
    qvpump::infusion_rate{12.724219 / 1000.0, 60},
    qvpump::infusion_rate{12.729801 / 1000.0, 60},
    qvpump::infusion_rate{12.735384 / 1000.0, 60},
    qvpump::infusion_rate{12.740966 / 1000.0, 60},
    qvpump::infusion_rate{12.746549 / 1000.0, 60},
    qvpump::infusion_rate{12.75213 / 1000.0, 60},
    qvpump::infusion_rate{12.757711 / 1000.0, 60},
    qvpump::infusion_rate{12.763294 / 1000.0, 60},
    qvpump::infusion_rate{12.768877 / 1000.0, 60},
    qvpump::infusion_rate{12.774457 / 1000.0, 60},
    qvpump::infusion_rate{12.78004 / 1000.0, 60},
    qvpump::infusion_rate{12.785622 / 1000.0, 60},
    qvpump::infusion_rate{12.791204 / 1000.0, 60},
    qvpump::infusion_rate{12.796785 / 1000.0, 60},
    qvpump::infusion_rate{12.802367 / 1000.0, 60},
    qvpump::infusion_rate{12.80795 / 1000.0, 60},
    qvpump::infusion_rate{12.813533 / 1000.0, 60},
    qvpump::infusion_rate{12.819113 / 1000.0, 60},
    qvpump::infusion_rate{12.824696 / 1000.0, 60},
    qvpump::infusion_rate{12.830278 / 1000.0, 60},
    qvpump::infusion_rate{12.83586 / 1000.0, 60},
    qvpump::infusion_rate{12.841443 / 1000.0, 60},
    qvpump::infusion_rate{12.847025 / 1000.0, 60},
    qvpump::infusion_rate{12.852606 / 1000.0, 60},
    qvpump::infusion_rate{12.858189 / 1000.0, 60},
    qvpump::infusion_rate{12.8637705 / 1000.0, 60},
    qvpump::infusion_rate{12.869353 / 1000.0, 60},
    qvpump::infusion_rate{12.874934 / 1000.0, 60},
    qvpump::infusion_rate{12.880516 / 1000.0, 60},
    qvpump::infusion_rate{12.886099 / 1000.0, 60},
    qvpump::infusion_rate{12.891681 / 1000.0, 60},
    qvpump::infusion_rate{12.897262 / 1000.0, 60},
    qvpump::infusion_rate{12.902844 / 1000.0, 60},
    qvpump::infusion_rate{12.908426 / 1000.0, 60},
    qvpump::infusion_rate{12.914009 / 1000.0, 60},
    qvpump::infusion_rate{12.91959 / 1000.0, 60},
    qvpump::infusion_rate{12.925172 / 1000.0, 60},
    qvpump::infusion_rate{12.930755 / 1000.0, 60},
    qvpump::infusion_rate{12.9363365 / 1000.0, 60},
    qvpump::infusion_rate{12.941917 / 1000.0, 60},
    qvpump::infusion_rate{12.9475 / 1000.0, 60},
    qvpump::infusion_rate{12.953082 / 1000.0, 60},
    qvpump::infusion_rate{12.958665 / 1000.0, 60},
    qvpump::infusion_rate{12.964247 / 1000.0, 60},
    qvpump::infusion_rate{12.96983 / 1000.0, 60},
    qvpump::infusion_rate{12.97541 / 1000.0, 60},
    qvpump::infusion_rate{12.980992 / 1000.0, 60},
    qvpump::infusion_rate{12.986575 / 1000.0, 60},
    qvpump::infusion_rate{12.992158 / 1000.0, 60},
    qvpump::infusion_rate{12.997738 / 1000.0, 60},
    qvpump::infusion_rate{13.003321 / 1000.0, 60},
    qvpump::infusion_rate{13.0089035 / 1000.0, 60},
    qvpump::infusion_rate{13.014485 / 1000.0, 60},
    qvpump::infusion_rate{13.020066 / 1000.0, 60},
    qvpump::infusion_rate{13.025649 / 1000.0, 60},
    qvpump::infusion_rate{13.031231 / 1000.0, 60},
    qvpump::infusion_rate{13.036814 / 1000.0, 60},
    qvpump::infusion_rate{13.042395 / 1000.0, 60},
    qvpump::infusion_rate{13.0479765 / 1000.0, 60},
    qvpump::infusion_rate{13.053559 / 1000.0, 60},
    qvpump::infusion_rate{13.059141 / 1000.0, 60},
    qvpump::infusion_rate{13.064724 / 1000.0, 60},
    qvpump::infusion_rate{13.070306 / 1000.0, 60},
    qvpump::infusion_rate{13.075887 / 1000.0, 60},
    qvpump::infusion_rate{13.08147 / 1000.0, 60},
    qvpump::infusion_rate{13.087051 / 1000.0, 60},
    qvpump::infusion_rate{13.092634 / 1000.0, 60},
    qvpump::infusion_rate{13.098215 / 1000.0, 60},
    qvpump::infusion_rate{13.103797 / 1000.0, 60},
    qvpump::infusion_rate{13.10938 / 1000.0, 60},
    qvpump::infusion_rate{13.114961 / 1000.0, 60},
    qvpump::infusion_rate{13.120543 / 1000.0, 60},
    qvpump::infusion_rate{13.126125 / 1000.0, 60},
    qvpump::infusion_rate{13.131707 / 1000.0, 60},
    qvpump::infusion_rate{13.13729 / 1000.0, 60},
    qvpump::infusion_rate{13.142871 / 1000.0, 60},
    qvpump::infusion_rate{13.148453 / 1000.0, 60},
    qvpump::infusion_rate{13.154036 / 1000.0, 60},
    qvpump::infusion_rate{13.159616 / 1000.0, 60},
    qvpump::infusion_rate{13.165198 / 1000.0, 60},
    qvpump::infusion_rate{13.170781 / 1000.0, 60},
    qvpump::infusion_rate{13.176363 / 1000.0, 60},
    qvpump::infusion_rate{13.181946 / 1000.0, 60},
    qvpump::infusion_rate{13.187529 / 1000.0, 60},
    qvpump::infusion_rate{13.1931095 / 1000.0, 60},
    qvpump::infusion_rate{13.198691 / 1000.0, 60},
    qvpump::infusion_rate{13.204274 / 1000.0, 60},
    qvpump::infusion_rate{13.209856 / 1000.0, 60},
    qvpump::infusion_rate{13.215437 / 1000.0, 60},
    qvpump::infusion_rate{13.22102 / 1000.0, 60},
    qvpump::infusion_rate{13.226602 / 1000.0, 60},
    qvpump::infusion_rate{13.232184 / 1000.0, 60},
    qvpump::infusion_rate{13.237766 / 1000.0, 60},
    qvpump::infusion_rate{13.243347 / 1000.0, 60},
    qvpump::infusion_rate{13.24893 / 1000.0, 60},
    qvpump::infusion_rate{13.254512 / 1000.0, 60},
    qvpump::infusion_rate{13.260093 / 1000.0, 60},
    qvpump::infusion_rate{13.265676 / 1000.0, 60},
    qvpump::infusion_rate{13.271257 / 1000.0, 60},
    qvpump::infusion_rate{13.27684 / 1000.0, 60},
    qvpump::infusion_rate{13.282421 / 1000.0, 60},
    qvpump::infusion_rate{13.288005 / 1000.0, 60},
    qvpump::infusion_rate{13.293605 / 1000.0, 60},
    qvpump::infusion_rate{13.299301 / 1000.0, 60},
    qvpump::infusion_rate{13.304996 / 1000.0, 60},
    qvpump::infusion_rate{13.310692 / 1000.0, 60},
    qvpump::infusion_rate{13.316387 / 1000.0, 60},
    qvpump::infusion_rate{13.3220825 / 1000.0, 60},
    qvpump::infusion_rate{13.327778 / 1000.0, 60},
    qvpump::infusion_rate{13.333472 / 1000.0, 60},
    qvpump::infusion_rate{13.339169 / 1000.0, 60},
    qvpump::infusion_rate{13.344863 / 1000.0, 60},
    qvpump::infusion_rate{13.350559 / 1000.0, 60},
    qvpump::infusion_rate{13.356254 / 1000.0, 60},
    qvpump::infusion_rate{13.36195 / 1000.0, 60},
    qvpump::infusion_rate{13.367644 / 1000.0, 60},
    qvpump::infusion_rate{13.373341 / 1000.0, 60},
    qvpump::infusion_rate{13.379035 / 1000.0, 60},
    qvpump::infusion_rate{13.384731 / 1000.0, 60},
    qvpump::infusion_rate{13.390427 / 1000.0, 60},
    qvpump::infusion_rate{13.396121 / 1000.0, 60},
    qvpump::infusion_rate{13.401817 / 1000.0, 60},
    qvpump::infusion_rate{13.407513 / 1000.0, 60},
    qvpump::infusion_rate{13.413208 / 1000.0, 60},
    qvpump::infusion_rate{13.418904 / 1000.0, 60},
    qvpump::infusion_rate{13.424599 / 1000.0, 60},
    qvpump::infusion_rate{13.430295 / 1000.0, 60},
    qvpump::infusion_rate{13.435989 / 1000.0, 60},
    qvpump::infusion_rate{13.441686 / 1000.0, 60},
    qvpump::infusion_rate{13.44738 / 1000.0, 60},
    qvpump::infusion_rate{13.453076 / 1000.0, 60},
    qvpump::infusion_rate{13.458771 / 1000.0, 60},
    qvpump::infusion_rate{13.464466 / 1000.0, 60},
    qvpump::infusion_rate{13.470161 / 1000.0, 60},
    qvpump::infusion_rate{13.475857 / 1000.0, 60},
    qvpump::infusion_rate{13.481552 / 1000.0, 60},
    qvpump::infusion_rate{13.487247 / 1000.0, 60},
    qvpump::infusion_rate{13.492944 / 1000.0, 60},
    qvpump::infusion_rate{13.498638 / 1000.0, 60},
    qvpump::infusion_rate{13.504334 / 1000.0, 60},
    qvpump::infusion_rate{13.510029 / 1000.0, 60},
    qvpump::infusion_rate{13.515725 / 1000.0, 60},
    qvpump::infusion_rate{13.521505 / 1000.0, 60},
    qvpump::infusion_rate{13.527363 / 1000.0, 60},
    qvpump::infusion_rate{13.533218 / 1000.0, 60},
    qvpump::infusion_rate{13.539074 / 1000.0, 60},
    qvpump::infusion_rate{13.5449295 / 1000.0, 60},
    qvpump::infusion_rate{13.550785 / 1000.0, 60},
    qvpump::infusion_rate{13.556641 / 1000.0, 60},
    qvpump::infusion_rate{13.562496 / 1000.0, 60},
    qvpump::infusion_rate{13.568352 / 1000.0, 60},
    qvpump::infusion_rate{13.574207 / 1000.0, 60},
    qvpump::infusion_rate{13.580063 / 1000.0, 60},
    qvpump::infusion_rate{13.58592 / 1000.0, 60},
    qvpump::infusion_rate{13.591776 / 1000.0, 60},
    qvpump::infusion_rate{13.597631 / 1000.0, 60},
    qvpump::infusion_rate{13.603615 / 1000.0, 60},
    qvpump::infusion_rate{13.609679 / 1000.0, 60},
    qvpump::infusion_rate{13.615745 / 1000.0, 60},
    qvpump::infusion_rate{13.621809 / 1000.0, 60},
    qvpump::infusion_rate{13.627874 / 1000.0, 60},
    qvpump::infusion_rate{13.633941 / 1000.0, 60},
    qvpump::infusion_rate{13.640005 / 1000.0, 60},
    qvpump::infusion_rate{13.6460705 / 1000.0, 60},
    qvpump::infusion_rate{13.652135 / 1000.0, 60},
    qvpump::infusion_rate{13.6582 / 1000.0, 60},
    qvpump::infusion_rate{13.664267 / 1000.0, 60},
    qvpump::infusion_rate{13.670331 / 1000.0, 60},
    qvpump::infusion_rate{13.676396 / 1000.0, 60},
    qvpump::infusion_rate{13.682461 / 1000.0, 60},
    qvpump::infusion_rate{13.688526 / 1000.0, 60},
    qvpump::infusion_rate{13.694591 / 1000.0, 60},
    qvpump::infusion_rate{13.700656 / 1000.0, 60},
    qvpump::infusion_rate{13.70672 / 1000.0, 60},
    qvpump::infusion_rate{13.712786 / 1000.0, 60},
    qvpump::infusion_rate{13.71885 / 1000.0, 60},
    qvpump::infusion_rate{13.724917 / 1000.0, 60},
    qvpump::infusion_rate{13.730982 / 1000.0, 60},
    qvpump::infusion_rate{13.737047 / 1000.0, 60},
    qvpump::infusion_rate{13.743112 / 1000.0, 60},
    qvpump::infusion_rate{13.749177 / 1000.0, 60},
    qvpump::infusion_rate{13.755243 / 1000.0, 60},
    qvpump::infusion_rate{13.761158 / 1000.0, 60},
    qvpump::infusion_rate{13.767056 / 1000.0, 60},
    qvpump::infusion_rate{13.772956 / 1000.0, 60},
    qvpump::infusion_rate{13.778854 / 1000.0, 60},
    qvpump::infusion_rate{13.784754 / 1000.0, 60},
    qvpump::infusion_rate{13.790652 / 1000.0, 60},
    qvpump::infusion_rate{13.796552 / 1000.0, 60},
    qvpump::infusion_rate{13.80245 / 1000.0, 60},
    qvpump::infusion_rate{13.80835 / 1000.0, 60},
    qvpump::infusion_rate{13.814248 / 1000.0, 60},
    qvpump::infusion_rate{13.820147 / 1000.0, 60},
    qvpump::infusion_rate{13.826046 / 1000.0, 60},
    qvpump::infusion_rate{13.831944 / 1000.0, 60},
    qvpump::infusion_rate{13.837844 / 1000.0, 60},
    qvpump::infusion_rate{13.843742 / 1000.0, 60},
    qvpump::infusion_rate{13.849642 / 1000.0, 60},
    qvpump::infusion_rate{13.85554 / 1000.0, 60},
    qvpump::infusion_rate{13.86144 / 1000.0, 60},
    qvpump::infusion_rate{13.867338 / 1000.0, 60},
    qvpump::infusion_rate{13.873238 / 1000.0, 60},
    qvpump::infusion_rate{13.879138 / 1000.0, 60},
    qvpump::infusion_rate{13.8850355 / 1000.0, 60},
    qvpump::infusion_rate{13.890934 / 1000.0, 60},
    qvpump::infusion_rate{13.896833 / 1000.0, 60},
    qvpump::infusion_rate{13.902732 / 1000.0, 60},
    qvpump::infusion_rate{13.908632 / 1000.0, 60},
    qvpump::infusion_rate{13.91453 / 1000.0, 60},
    qvpump::infusion_rate{13.92043 / 1000.0, 60},
    qvpump::infusion_rate{13.926328 / 1000.0, 60},
    qvpump::infusion_rate{13.932228 / 1000.0, 60},
    qvpump::infusion_rate{13.9381275 / 1000.0, 60},
    qvpump::infusion_rate{13.944026 / 1000.0, 60},
    qvpump::infusion_rate{13.949925 / 1000.0, 60},
    qvpump::infusion_rate{13.955824 / 1000.0, 60},
    qvpump::infusion_rate{13.961721 / 1000.0, 60},
    qvpump::infusion_rate{13.967622 / 1000.0, 60},
    qvpump::infusion_rate{13.97352 / 1000.0, 60},
    qvpump::infusion_rate{13.97942 / 1000.0, 60},
    qvpump::infusion_rate{13.985318 / 1000.0, 60},
    qvpump::infusion_rate{13.9912615 / 1000.0, 60},
    qvpump::infusion_rate{13.997326 / 1000.0, 60},
    qvpump::infusion_rate{14.003391 / 1000.0, 60},
    qvpump::infusion_rate{14.009456 / 1000.0, 60},
    qvpump::infusion_rate{14.015523 / 1000.0, 60},
    qvpump::infusion_rate{14.021587 / 1000.0, 60},
    qvpump::infusion_rate{14.027653 / 1000.0, 60},
    qvpump::infusion_rate{14.033717 / 1000.0, 60},
    qvpump::infusion_rate{14.039783 / 1000.0, 60},
    qvpump::infusion_rate{14.045849 / 1000.0, 60},
    qvpump::infusion_rate{14.051913 / 1000.0, 60},
    qvpump::infusion_rate{14.057979 / 1000.0, 60},
    qvpump::infusion_rate{14.064043 / 1000.0, 60},
    qvpump::infusion_rate{14.070108 / 1000.0, 60},
    qvpump::infusion_rate{14.076173 / 1000.0, 60},
    qvpump::infusion_rate{14.082238 / 1000.0, 60},
    qvpump::infusion_rate{14.088303 / 1000.0, 60},
    qvpump::infusion_rate{14.094368 / 1000.0, 60},
    qvpump::infusion_rate{14.100434 / 1000.0, 60},
    qvpump::infusion_rate{14.106499 / 1000.0, 60},
    qvpump::infusion_rate{14.112564 / 1000.0, 60},
    qvpump::infusion_rate{14.1186285 / 1000.0, 60},
    qvpump::infusion_rate{14.124694 / 1000.0, 60},
    qvpump::infusion_rate{14.130758 / 1000.0, 60},
    qvpump::infusion_rate{14.136826 / 1000.0, 60},
    qvpump::infusion_rate{14.14289 / 1000.0, 60},
    qvpump::infusion_rate{14.148955 / 1000.0, 60},
    qvpump::infusion_rate{14.15502 / 1000.0, 60},
    qvpump::infusion_rate{14.161085 / 1000.0, 60},
    qvpump::infusion_rate{14.16715 / 1000.0, 60},
    qvpump::infusion_rate{14.173215 / 1000.0, 60},
    qvpump::infusion_rate{14.179279 / 1000.0, 60},
    qvpump::infusion_rate{14.185346 / 1000.0, 60},
    qvpump::infusion_rate{14.191411 / 1000.0, 60},
    qvpump::infusion_rate{14.197475 / 1000.0, 60},
    qvpump::infusion_rate{14.203541 / 1000.0, 60},
    qvpump::infusion_rate{14.209605 / 1000.0, 60},
    qvpump::infusion_rate{14.215671 / 1000.0, 60},
    qvpump::infusion_rate{14.221735 / 1000.0, 60},
    qvpump::infusion_rate{14.2278 / 1000.0, 60},
    qvpump::infusion_rate{14.23384 / 1000.0, 60},
    qvpump::infusion_rate{14.239862 / 1000.0, 60},
    qvpump::infusion_rate{14.245887 / 1000.0, 60},
    qvpump::infusion_rate{14.251909 / 1000.0, 60},
    qvpump::infusion_rate{14.257935 / 1000.0, 60},
    qvpump::infusion_rate{14.263959 / 1000.0, 60},
    qvpump::infusion_rate{14.269981 / 1000.0, 60},
    qvpump::infusion_rate{14.276006 / 1000.0, 60},
    qvpump::infusion_rate{14.282028 / 1000.0, 60},
    qvpump::infusion_rate{14.2880535 / 1000.0, 60},
    qvpump::infusion_rate{14.294076 / 1000.0, 60},
    qvpump::infusion_rate{14.300098 / 1000.0, 60},
    qvpump::infusion_rate{14.306123 / 1000.0, 60},
    qvpump::infusion_rate{14.312146 / 1000.0, 60},
    qvpump::infusion_rate{14.318171 / 1000.0, 60},
    qvpump::infusion_rate{14.324193 / 1000.0, 60},
    qvpump::infusion_rate{14.330217 / 1000.0, 60},
    qvpump::infusion_rate{14.336241 / 1000.0, 60},
    qvpump::infusion_rate{14.342265 / 1000.0, 60},
    qvpump::infusion_rate{14.348288 / 1000.0, 60},
    qvpump::infusion_rate{14.354312 / 1000.0, 60},
    qvpump::infusion_rate{14.360334 / 1000.0, 60},
    qvpump::infusion_rate{14.366358 / 1000.0, 60},
    qvpump::infusion_rate{14.372382 / 1000.0, 60},
    qvpump::infusion_rate{14.378407 / 1000.0, 60},
    qvpump::infusion_rate{14.384429 / 1000.0, 60},
    qvpump::infusion_rate{14.390453 / 1000.0, 60},
    qvpump::infusion_rate{14.396477 / 1000.0, 60},
    qvpump::infusion_rate{14.402501 / 1000.0, 60},
    qvpump::infusion_rate{14.408524 / 1000.0, 60},
    qvpump::infusion_rate{14.414548 / 1000.0, 60},
    qvpump::infusion_rate{14.420571 / 1000.0, 60},
    qvpump::infusion_rate{14.426596 / 1000.0, 60},
    qvpump::infusion_rate{14.432618 / 1000.0, 60},
    qvpump::infusion_rate{14.438641 / 1000.0, 60},
    qvpump::infusion_rate{14.444666 / 1000.0, 60},
    qvpump::infusion_rate{14.450688 / 1000.0, 60},
    qvpump::infusion_rate{14.456713 / 1000.0, 60},
    qvpump::infusion_rate{14.462735 / 1000.0, 60},
    qvpump::infusion_rate{14.46876 / 1000.0, 60},
    qvpump::infusion_rate{14.4747 / 1000.0, 60},
    qvpump::infusion_rate{14.48064 / 1000.0, 60},
    qvpump::infusion_rate{14.486581 / 1000.0, 60},
    qvpump::infusion_rate{14.492521 / 1000.0, 60},
    qvpump::infusion_rate{14.498463 / 1000.0, 60},
    qvpump::infusion_rate{14.504403 / 1000.0, 60},
    qvpump::infusion_rate{14.510344 / 1000.0, 60},
    qvpump::infusion_rate{14.516284 / 1000.0, 60},
    qvpump::infusion_rate{14.522223 / 1000.0, 60},
    qvpump::infusion_rate{14.528166 / 1000.0, 60},
    qvpump::infusion_rate{14.534106 / 1000.0, 60},
    qvpump::infusion_rate{14.540046 / 1000.0, 60},
    qvpump::infusion_rate{14.545986 / 1000.0, 60},
    qvpump::infusion_rate{14.551927 / 1000.0, 60},
    qvpump::infusion_rate{14.557867 / 1000.0, 60},
    qvpump::infusion_rate{14.5638075 / 1000.0, 60},
    qvpump::infusion_rate{14.569748 / 1000.0, 60},
    qvpump::infusion_rate{14.575689 / 1000.0, 60},
    qvpump::infusion_rate{14.58163 / 1000.0, 60},
    qvpump::infusion_rate{14.58757 / 1000.0, 60},
    qvpump::infusion_rate{14.59351 / 1000.0, 60},
    qvpump::infusion_rate{14.59945 / 1000.0, 60},
    qvpump::infusion_rate{14.605391 / 1000.0, 60},
    qvpump::infusion_rate{14.611331 / 1000.0, 60},
    qvpump::infusion_rate{14.617273 / 1000.0, 60},
    qvpump::infusion_rate{14.623213 / 1000.0, 60},
    qvpump::infusion_rate{14.629153 / 1000.0, 60},
    qvpump::infusion_rate{14.635094 / 1000.0, 60},
    qvpump::infusion_rate{14.641034 / 1000.0, 60},
    qvpump::infusion_rate{14.646974 / 1000.0, 60},
    qvpump::infusion_rate{14.652916 / 1000.0, 60},
    qvpump::infusion_rate{14.658856 / 1000.0, 60},
    qvpump::infusion_rate{14.664797 / 1000.0, 60},
    qvpump::infusion_rate{14.670736 / 1000.0, 60},
    qvpump::infusion_rate{14.676677 / 1000.0, 60},
    qvpump::infusion_rate{14.682617 / 1000.0, 60},
    qvpump::infusion_rate{14.688558 / 1000.0, 60},
    qvpump::infusion_rate{14.694498 / 1000.0, 60},
    qvpump::infusion_rate{14.700439 / 1000.0, 60},
    qvpump::infusion_rate{14.706395 / 1000.0, 60},
    qvpump::infusion_rate{14.712376 / 1000.0, 60},
    qvpump::infusion_rate{14.718358 / 1000.0, 60},
    qvpump::infusion_rate{14.72434 / 1000.0, 60},
    qvpump::infusion_rate{14.730323 / 1000.0, 60},
    qvpump::infusion_rate{14.736305 / 1000.0, 60},
    qvpump::infusion_rate{14.742288 / 1000.0, 60},
    qvpump::infusion_rate{14.74827 / 1000.0, 60},
    qvpump::infusion_rate{14.754251 / 1000.0, 60},
    qvpump::infusion_rate{14.760233 / 1000.0, 60},
    qvpump::infusion_rate{14.766215 / 1000.0, 60},
    qvpump::infusion_rate{14.772198 / 1000.0, 60},
    qvpump::infusion_rate{14.77818 / 1000.0, 60},
    qvpump::infusion_rate{14.784161 / 1000.0, 60},
    qvpump::infusion_rate{14.790143 / 1000.0, 60},
    qvpump::infusion_rate{14.796125 / 1000.0, 60},
    qvpump::infusion_rate{14.802108 / 1000.0, 60},
    qvpump::infusion_rate{14.808088 / 1000.0, 60},
    qvpump::infusion_rate{14.814071 / 1000.0, 60},
    qvpump::infusion_rate{14.820053 / 1000.0, 60},
    qvpump::infusion_rate{14.8260355 / 1000.0, 60},
    qvpump::infusion_rate{14.832018 / 1000.0, 60},
    qvpump::infusion_rate{14.837998 / 1000.0, 60},
    qvpump::infusion_rate{14.843981 / 1000.0, 60},
    qvpump::infusion_rate{14.849963 / 1000.0, 60},
    qvpump::infusion_rate{14.855946 / 1000.0, 60},
    qvpump::infusion_rate{14.861928 / 1000.0, 60},
    qvpump::infusion_rate{14.86791 / 1000.0, 60},
    qvpump::infusion_rate{14.873893 / 1000.0, 60},
    qvpump::infusion_rate{14.879873 / 1000.0, 60},
    qvpump::infusion_rate{14.885856 / 1000.0, 60},
    qvpump::infusion_rate{14.891838 / 1000.0, 60},
    qvpump::infusion_rate{14.89782 / 1000.0, 60},
    qvpump::infusion_rate{14.903803 / 1000.0, 60},
    qvpump::infusion_rate{14.909783 / 1000.0, 60},
    qvpump::infusion_rate{14.915766 / 1000.0, 60},
    qvpump::infusion_rate{14.921748 / 1000.0, 60},
    qvpump::infusion_rate{14.927731 / 1000.0, 60},
    qvpump::infusion_rate{14.933711 / 1000.0, 60},
    qvpump::infusion_rate{14.939693 / 1000.0, 60},
    qvpump::infusion_rate{14.945676 / 1000.0, 60},
    qvpump::infusion_rate{14.951658 / 1000.0, 60},
    qvpump::infusion_rate{14.957641 / 1000.0, 60},
    qvpump::infusion_rate{14.963621 / 1000.0, 60},
    qvpump::infusion_rate{14.969604 / 1000.0, 60},
    qvpump::infusion_rate{14.975586 / 1000.0, 60},
    qvpump::infusion_rate{14.981568 / 1000.0, 60},
    qvpump::infusion_rate{14.987551 / 1000.0, 60},
    qvpump::infusion_rate{14.993532 / 1000.0, 60},
    qvpump::infusion_rate{14.999516 / 1000.0, 60},
    qvpump::infusion_rate{15.005496 / 1000.0, 60},
    qvpump::infusion_rate{15.011478 / 1000.0, 60},
    qvpump::infusion_rate{15.017461 / 1000.0, 60},
    qvpump::infusion_rate{15.023443 / 1000.0, 60},
    qvpump::infusion_rate{15.029424 / 1000.0, 60},
    qvpump::infusion_rate{15.035406 / 1000.0, 60},
    qvpump::infusion_rate{15.041374 / 1000.0, 60},
    qvpump::infusion_rate{15.0473385 / 1000.0, 60},
    qvpump::infusion_rate{15.053303 / 1000.0, 60},
    qvpump::infusion_rate{15.059266 / 1000.0, 60},
    qvpump::infusion_rate{15.06523 / 1000.0, 60},
    qvpump::infusion_rate{15.071196 / 1000.0, 60},
    qvpump::infusion_rate{15.07716 / 1000.0, 60},
    qvpump::infusion_rate{15.083124 / 1000.0, 60},
    qvpump::infusion_rate{15.0890875 / 1000.0, 60},
    qvpump::infusion_rate{15.095054 / 1000.0, 60},
    qvpump::infusion_rate{15.101016 / 1000.0, 60},
    qvpump::infusion_rate{15.106981 / 1000.0, 60},
    qvpump::infusion_rate{15.112946 / 1000.0, 60},
    qvpump::infusion_rate{15.11891 / 1000.0, 60},
    qvpump::infusion_rate{15.124875 / 1000.0, 60},
    qvpump::infusion_rate{15.130837 / 1000.0, 60},
    qvpump::infusion_rate{15.136803 / 1000.0, 60},
    qvpump::infusion_rate{15.142767 / 1000.0, 60},
    qvpump::infusion_rate{15.148731 / 1000.0, 60},
    qvpump::infusion_rate{15.154695 / 1000.0, 60},
    qvpump::infusion_rate{15.160659 / 1000.0, 60},
    qvpump::infusion_rate{15.166623 / 1000.0, 60},
    qvpump::infusion_rate{15.172588 / 1000.0, 60},
    qvpump::infusion_rate{15.178559 / 1000.0, 60},
    qvpump::infusion_rate{15.184607 / 1000.0, 60},
    qvpump::infusion_rate{15.190655 / 1000.0, 60},
    qvpump::infusion_rate{15.196702 / 1000.0, 60},
    qvpump::infusion_rate{15.202748 / 1000.0, 60},
    qvpump::infusion_rate{15.208796 / 1000.0, 60},
    qvpump::infusion_rate{15.214844 / 1000.0, 60},
    qvpump::infusion_rate{15.220891 / 1000.0, 60},
    qvpump::infusion_rate{15.226937 / 1000.0, 60},
    qvpump::infusion_rate{15.232985 / 1000.0, 60},
    qvpump::infusion_rate{15.239032 / 1000.0, 60},
    qvpump::infusion_rate{15.245078 / 1000.0, 60},
    qvpump::infusion_rate{15.251125 / 1000.0, 60},
    qvpump::infusion_rate{15.257172 / 1000.0, 60},
    qvpump::infusion_rate{15.263219 / 1000.0, 60},
    qvpump::infusion_rate{15.269266 / 1000.0, 60},
    qvpump::infusion_rate{15.275314 / 1000.0, 60},
    qvpump::infusion_rate{15.281362 / 1000.0, 60},
    qvpump::infusion_rate{15.287408 / 1000.0, 60},
    qvpump::infusion_rate{15.293455 / 1000.0, 60},
    qvpump::infusion_rate{15.299501 / 1000.0, 60},
    qvpump::infusion_rate{15.305549 / 1000.0, 60},
    qvpump::infusion_rate{15.311596 / 1000.0, 60},
    qvpump::infusion_rate{15.317642 / 1000.0, 60},
    qvpump::infusion_rate{15.323689 / 1000.0, 60},
    qvpump::infusion_rate{15.329738 / 1000.0, 60},
    qvpump::infusion_rate{15.335785 / 1000.0, 60},
    qvpump::infusion_rate{15.341831 / 1000.0, 60},
    qvpump::infusion_rate{15.347878 / 1000.0, 60},
    qvpump::infusion_rate{15.353927 / 1000.0, 60},
    qvpump::infusion_rate{15.359974 / 1000.0, 60},
    qvpump::infusion_rate{15.36602 / 1000.0, 60},
    qvpump::infusion_rate{15.372067 / 1000.0, 60},
    qvpump::infusion_rate{15.378115 / 1000.0, 60},
    qvpump::infusion_rate{15.384161 / 1000.0, 60},
    qvpump::infusion_rate{15.390208 / 1000.0, 60},
    qvpump::infusion_rate{15.396255 / 1000.0, 60},
    qvpump::infusion_rate{15.402302 / 1000.0, 60},
    qvpump::infusion_rate{15.40835 / 1000.0, 60},
    qvpump::infusion_rate{15.414397 / 1000.0, 60},
    qvpump::infusion_rate{15.420405 / 1000.0, 60},
    qvpump::infusion_rate{15.42637 / 1000.0, 60},
    qvpump::infusion_rate{15.432333 / 1000.0, 60},
    qvpump::infusion_rate{15.438297 / 1000.0, 60},
    qvpump::infusion_rate{15.4442625 / 1000.0, 60},
    qvpump::infusion_rate{15.450227 / 1000.0, 60},
    qvpump::infusion_rate{15.456191 / 1000.0, 60},
    qvpump::infusion_rate{15.462156 / 1000.0, 60},
    qvpump::infusion_rate{15.468121 / 1000.0, 60},
    qvpump::infusion_rate{15.474083 / 1000.0, 60},
    qvpump::infusion_rate{15.480048 / 1000.0, 60},
    qvpump::infusion_rate{15.486012 / 1000.0, 60},
    qvpump::infusion_rate{15.491977 / 1000.0, 60},
    qvpump::infusion_rate{15.497942 / 1000.0, 60},
    qvpump::infusion_rate{15.503904 / 1000.0, 60},
    qvpump::infusion_rate{15.50987 / 1000.0, 60},
    qvpump::infusion_rate{15.515834 / 1000.0, 60},
    qvpump::infusion_rate{15.521798 / 1000.0, 60},
    qvpump::infusion_rate{15.527763 / 1000.0, 60},
    qvpump::infusion_rate{15.533726 / 1000.0, 60},
    qvpump::infusion_rate{15.53969 / 1000.0, 60},
    qvpump::infusion_rate{15.545655 / 1000.0, 60},
    qvpump::infusion_rate{15.55162 / 1000.0, 60},
    qvpump::infusion_rate{15.557583 / 1000.0, 60},
    qvpump::infusion_rate{15.563547 / 1000.0, 60},
    qvpump::infusion_rate{15.569511 / 1000.0, 60},
    qvpump::infusion_rate{15.575477 / 1000.0, 60},
    qvpump::infusion_rate{15.581441 / 1000.0, 60},
    qvpump::infusion_rate{15.587405 / 1000.0, 60},
    qvpump::infusion_rate{15.59337 / 1000.0, 60},
    qvpump::infusion_rate{15.599333 / 1000.0, 60},
    qvpump::infusion_rate{15.605297 / 1000.0, 60},
    qvpump::infusion_rate{15.611262 / 1000.0, 60},
    qvpump::infusion_rate{15.617227 / 1000.0, 60},
    qvpump::infusion_rate{15.623191 / 1000.0, 60},
    qvpump::infusion_rate{15.629154 / 1000.0, 60},
    qvpump::infusion_rate{15.6351185 / 1000.0, 60},
    qvpump::infusion_rate{15.641084 / 1000.0, 60},
    qvpump::infusion_rate{15.647048 / 1000.0, 60},
    qvpump::infusion_rate{15.65301 / 1000.0, 60},
    qvpump::infusion_rate{15.658976 / 1000.0, 60},
    qvpump::infusion_rate{15.66494 / 1000.0, 60},
    qvpump::infusion_rate{15.670904 / 1000.0, 60},
    qvpump::infusion_rate{15.676869 / 1000.0, 60},
    qvpump::infusion_rate{15.682832 / 1000.0, 60},
    qvpump::infusion_rate{15.688797 / 1000.0, 60},
    qvpump::infusion_rate{15.694761 / 1000.0, 60},
    qvpump::infusion_rate{15.700726 / 1000.0, 60},
    qvpump::infusion_rate{15.706691 / 1000.0, 60},
    qvpump::infusion_rate{15.712655 / 1000.0, 60},
    qvpump::infusion_rate{15.718619 / 1000.0, 60},
    qvpump::infusion_rate{15.724583 / 1000.0, 60},
    qvpump::infusion_rate{15.730547 / 1000.0, 60},
    qvpump::infusion_rate{15.736511 / 1000.0, 60},
    qvpump::infusion_rate{15.742476 / 1000.0, 60},
    qvpump::infusion_rate{15.748441 / 1000.0, 60},
    qvpump::infusion_rate{15.754404 / 1000.0, 60},
    qvpump::infusion_rate{15.760368 / 1000.0, 60},
    qvpump::infusion_rate{15.766333 / 1000.0, 60},
    qvpump::infusion_rate{15.772298 / 1000.0, 60},
    qvpump::infusion_rate{15.77826 / 1000.0, 60},
    qvpump::infusion_rate{15.7842245 / 1000.0, 60},
    qvpump::infusion_rate{15.79019 / 1000.0, 60},
    qvpump::infusion_rate{15.796154 / 1000.0, 60},
    qvpump::infusion_rate{15.802118 / 1000.0, 60},
    qvpump::infusion_rate{15.808082 / 1000.0, 60},
    qvpump::infusion_rate{15.814048 / 1000.0, 60},
    qvpump::infusion_rate{15.820011 / 1000.0, 60},
    qvpump::infusion_rate{15.825975 / 1000.0, 60},
    qvpump::infusion_rate{15.83194 / 1000.0, 60},
    qvpump::infusion_rate{15.837905 / 1000.0, 60},
    qvpump::infusion_rate{15.843869 / 1000.0, 60},
    qvpump::infusion_rate{15.849832 / 1000.0, 60},
    qvpump::infusion_rate{15.855797 / 1000.0, 60},
    qvpump::infusion_rate{15.861761 / 1000.0, 60},
    qvpump::infusion_rate{15.867725 / 1000.0, 60},
    qvpump::infusion_rate{15.873689 / 1000.0, 60},
    qvpump::infusion_rate{15.879653 / 1000.0, 60},
    qvpump::infusion_rate{15.885618 / 1000.0, 60},
    qvpump::infusion_rate{15.891587 / 1000.0, 60},
    qvpump::infusion_rate{15.897573 / 1000.0, 60},
    qvpump::infusion_rate{15.903562 / 1000.0, 60},
    qvpump::infusion_rate{15.90955 / 1000.0, 60},
    qvpump::infusion_rate{15.915538 / 1000.0, 60},
    qvpump::infusion_rate{15.921526 / 1000.0, 60},
    qvpump::infusion_rate{15.927514 / 1000.0, 60},
    qvpump::infusion_rate{15.933502 / 1000.0, 60},
    qvpump::infusion_rate{15.93949 / 1000.0, 60},
    qvpump::infusion_rate{15.945478 / 1000.0, 60},
    qvpump::infusion_rate{15.951467 / 1000.0, 60},
    qvpump::infusion_rate{15.957455 / 1000.0, 60},
    qvpump::infusion_rate{15.963443 / 1000.0, 60},
    qvpump::infusion_rate{15.969431 / 1000.0, 60},
    qvpump::infusion_rate{15.975419 / 1000.0, 60},
    qvpump::infusion_rate{15.981407 / 1000.0, 60},
    qvpump::infusion_rate{15.987395 / 1000.0, 60},
    qvpump::infusion_rate{15.993383 / 1000.0, 60},
    qvpump::infusion_rate{15.99937 / 1000.0, 60},
    qvpump::infusion_rate{16.005358 / 1000.0, 60},
    qvpump::infusion_rate{16.011347 / 1000.0, 60},
    qvpump::infusion_rate{16.017334 / 1000.0, 60},
    qvpump::infusion_rate{16.023323 / 1000.0, 60},
    qvpump::infusion_rate{16.02931 / 1000.0, 60},
    qvpump::infusion_rate{16.035297 / 1000.0, 60},
    qvpump::infusion_rate{16.041286 / 1000.0, 60},
    qvpump::infusion_rate{16.047304 / 1000.0, 60},
    qvpump::infusion_rate{16.053324 / 1000.0, 60},
    qvpump::infusion_rate{16.059343 / 1000.0, 60},
    qvpump::infusion_rate{16.065361 / 1000.0, 60},
    qvpump::infusion_rate{16.07138 / 1000.0, 60},
    qvpump::infusion_rate{16.077398 / 1000.0, 60},
    qvpump::infusion_rate{16.083416 / 1000.0, 60},
    qvpump::infusion_rate{16.089436 / 1000.0, 60},
    qvpump::infusion_rate{16.095455 / 1000.0, 60},
    qvpump::infusion_rate{16.101473 / 1000.0, 60},
    qvpump::infusion_rate{16.10749 / 1000.0, 60},
    qvpump::infusion_rate{16.113512 / 1000.0, 60},
    qvpump::infusion_rate{16.11953 / 1000.0, 60},
    qvpump::infusion_rate{16.125547 / 1000.0, 60},
    qvpump::infusion_rate{16.131567 / 1000.0, 60},
    qvpump::infusion_rate{16.137587 / 1000.0, 60},
    qvpump::infusion_rate{16.143604 / 1000.0, 60},
    qvpump::infusion_rate{16.149624 / 1000.0, 60},
    qvpump::infusion_rate{16.155642 / 1000.0, 60},
    qvpump::infusion_rate{16.161661 / 1000.0, 60},
    qvpump::infusion_rate{16.167679 / 1000.0, 60},
    qvpump::infusion_rate{16.1737 / 1000.0, 60},
    qvpump::infusion_rate{16.179718 / 1000.0, 60},
    qvpump::infusion_rate{16.185736 / 1000.0, 60},
    qvpump::infusion_rate{16.191755 / 1000.0, 60},
    qvpump::infusion_rate{16.197773 / 1000.0, 60},
    qvpump::infusion_rate{16.203793 / 1000.0, 60},
    qvpump::infusion_rate{16.20981 / 1000.0, 60},
    qvpump::infusion_rate{16.21583 / 1000.0, 60},
    qvpump::infusion_rate{16.221848 / 1000.0, 60},
    qvpump::infusion_rate{16.227867 / 1000.0, 60},
    qvpump::infusion_rate{16.233887 / 1000.0, 60},
    qvpump::infusion_rate{16.239904 / 1000.0, 60},
    qvpump::infusion_rate{16.245922 / 1000.0, 60},
    qvpump::infusion_rate{16.251944 / 1000.0, 60},
    qvpump::infusion_rate{16.257961 / 1000.0, 60},
    qvpump::infusion_rate{16.263979 / 1000.0, 60},
    qvpump::infusion_rate{16.269997 / 1000.0, 60},
    qvpump::infusion_rate{16.276016 / 1000.0, 60},
    qvpump::infusion_rate{16.282036 / 1000.0, 60},
    qvpump::infusion_rate{16.288054 / 1000.0, 60},
    qvpump::infusion_rate{16.294075 / 1000.0, 60},
    qvpump::infusion_rate{16.300093 / 1000.0, 60},
    qvpump::infusion_rate{16.30611 / 1000.0, 60},
    qvpump::infusion_rate{16.31213 / 1000.0, 60},
    qvpump::infusion_rate{16.31815 / 1000.0, 60},
    qvpump::infusion_rate{16.324167 / 1000.0, 60},
    qvpump::infusion_rate{16.330185 / 1000.0, 60},
    qvpump::infusion_rate{16.336205 / 1000.0, 60},
    qvpump::infusion_rate{16.342224 / 1000.0, 60},
    qvpump::infusion_rate{16.348242 / 1000.0, 60},
    qvpump::infusion_rate{16.354261 / 1000.0, 60},
    qvpump::infusion_rate{16.36028 / 1000.0, 60},
    qvpump::infusion_rate{16.366299 / 1000.0, 60},
    qvpump::infusion_rate{16.372318 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60},
    qvpump::infusion_rate{16.378336 / 1000.0, 60} };


qvpump::infusion_rate_options device_rates = {device_rate_array.data(),
                                              device_rate_array.size()};

/* liters per second to milliliters per minute*/
float lps_to_mlpm(float lps) {
    return (lps * 1000.f) * 60.0f;
}

/* liters per second to milliliters per hour*/
float lps_to_lphr(float lps) {
    return (lps * 1000.0f) * (3600.0f);
}

void serialize_infusion_plan(infusion& infu) {
    const char* strs[] = {"zero", "slow",       "exact",   "possible",
                          "fast", "impossible", "unknown?"};
    bool can_log = USBSerial.availableForWrite();
    float tf = infu.plan.target_rate.liters / infu.plan.target_rate.seconds;
    float tf_mlpm = lps_to_mlpm(tf);

    if (can_log) {
        USBSerial.println("----Infusion Plan----");
        USBSerial.println(infu.medication.c_str());
        USBSerial.printf("Concentration: %f\n", infu.concentration);
        USBSerial.printf("Volume       : %f mL\n", infu.plan.target_rate.liters * 1000.0f);
        USBSerial.printf("Time         : %f hr\n", infu.total_time_milliseconds / float(3600 * 1000));
        USBSerial.printf("Remaining    : %f hr\n", infu.remaining_time_milliseconds / float(3600 * 1000));

        USBSerial.printf("Flow Rate    : %f mL/min\n", tf_mlpm);
        USBSerial.print("Planned      :\n");
    }
    uint32_t first_stage_idx = infu.plan.planned_indexs[0];
    if (first_stage_idx < infu.plan.device_options.count) {
        float f1      = infu.plan.device_options.rates[first_stage_idx].liters /
                        infu.plan.device_options.rates[first_stage_idx].seconds;
        float f1_mlpm = lps_to_mlpm(f1);
        if (can_log)
            USBSerial.printf("    Stage    : %f mL/min for %f s [%d]\n", f1_mlpm, infu.plan.planned_times[0], first_stage_idx);
    }

    uint32_t second_stage_idx = infu.plan.planned_indexs[1];
    if (second_stage_idx < infu.plan.device_options.count) {
        float f2 = infu.plan.device_options.rates[second_stage_idx].liters /
                   infu.plan.device_options.rates[second_stage_idx].seconds;
        float f2_mlpm = lps_to_mlpm(f2);
        if(can_log)
            USBSerial.printf("    Stage    : %f mL/min for %f s [%d]\n", f2_mlpm, infu.plan.planned_times[1], second_stage_idx);
    }

    if (can_log)
        USBSerial.printf("Status?      : %s\n", strs[infu.plan.rate_flag <= qvpump::impossible ? infu.plan.rate_flag : qvpump::impossible + 1]);
}

/* Configuration of pump, set these to values which properly represent the
 * requirements of the pump */
struct pump_driver_details {
    // The pump driver's *safe* expected input voltages
    float low_voltage  = 0.2f;
    float high_voltage = 3.0f;
    // The DAC's potential reference voltages*
    // assumes [0,Vref]
    // common microcontroller voltages, 3.3v and 5.0v
    float low_input_ref_voltage  = 3.3f;
    float high_input_ref_voltage = 5.0f;

    /* NOT USED */
    // The pump's expected flow rates given the lower and upper input voltages
    float low_flow_rate_mlpm  = 4.0;
    float high_flow_rate_mlpm = 24.0;

    // The DAC's maximum control signal, used to set the DAC's output to the
    // reference voltage assumes [0,In]
    uint32_t dac_high_input_option = 0xfff;
};

pump_driver_details pump_details{};

bool set_dac_voltage(uint16_t output, bool write_eeprom = false) {
    // #define MCP4725_I2CADDR_DEFAULT (0x62) ///< Default i2c address
    // #define MCP4725_CMD_WRITEDAC (0x40)    ///< Writes data to the DAC
    // #define MCP4725_CMD_WRITEDACEEPROM (0x60) ///< Writes data to the DAC and
    // the EEPROM (persisting the assigned
    ///< value after reset)
    M5.Ex_I2C.begin(EXT_I2C_PORT, PORTA_PIN_1, PORTA_PIN_0);

    uint8_t packet[3];

    packet[0] = 0x40 + (write_eeprom) * 0x20;  // MCP4725_CMD_WRITEDAC;
    // MCP4725 uses 4096 potential values -> 12 bits
    // Upper data bits (D11.D10.D9.D8.D7.D6.D5.D4)
    packet[1] = output / 16;  // lop off 4 bits
    // Lower data bits (D3.D2.D1.D0.x.x.x.x)
    packet[2] = (output % 16)
                << 4;  // place those lower data bits in second byte
    //M5.Ex_I2C.restart(0x62,false,40000);
    bool started = M5.Ex_I2C.start(0x62,false,40000);
    bool result = M5.Ex_I2C.write(packet, 3);
    bool stopped = M5.Ex_I2C.stop();
    
    // M5.Ex_I2C.release();
    bool restart = M5.Ex_I2C.start(0x62,false,100000) && M5.Ex_I2C.stop();

    if (USBSerial.availableForWrite()) {
        USBSerial.printf("Condition: [%d %d %d %d]\n\t[%d, %fv]\n", (int)started, (int)result, (int)stopped, (int)restart, output, ((float)output/(float)pump_details.dac_high_input_option) * pump_details.high_input_ref_voltage);
    }
    return result;
}

bool dac_connected() {
    M5.Ex_I2C.begin(EXT_I2C_PORT, PORTA_PIN_1, PORTA_PIN_0);
    bool started = M5.Ex_I2C.start(0x62,false,40000);
    bool stopped = M5.Ex_I2C.stop();
    return started && stopped;
}

/* TODO: Retry setting voltage in event of failure */
bool set_safe_voltage(float voltage, pump_driver_details d = pump_details,
                      bool hp_ref = true, bool set_eeprom = false) {
    
    if (voltage > d.high_voltage || std::isnan(voltage)) {
        USBSerial.printf("Cannot set voltage to %f > high limit %f\n", voltage, d.high_voltage);
        return false;
    }
    // special case 0.0f is always ok (turn off)
    if (voltage <= 0.0f) {
        return set_dac_voltage(0, set_eeprom);
    }
    if (voltage < d.low_voltage) {
        USBSerial.printf("Cannot set voltage to %f < low limit %f\n", voltage, d.low_voltage);
        return false;
    }
    // determine safe limits
    uint32_t hp_drive_upper_limit =
        (d.dac_high_input_option * d.high_voltage) / d.high_input_ref_voltage;
    uint32_t lp_drive_lower_limit =
        (d.dac_high_input_option * d.low_voltage) / d.low_input_ref_voltage;
    // pick vref for signal
    uint32_t hp_drive_option =
        (d.dac_high_input_option * voltage) / d.high_input_ref_voltage;
    uint32_t lp_drive_option =
        (d.dac_high_input_option * voltage) / d.low_input_ref_voltage;
    uint32_t drive_option = hp_ref ? hp_drive_option : lp_drive_option;
    if (drive_option > hp_drive_upper_limit ||
        drive_option < lp_drive_lower_limit) {
        float low_voltage  = float(drive_option) /
                             float(d.dac_high_input_option) *
                             d.low_input_ref_voltage;
        float high_voltage = float(drive_option) /
                             float(d.dac_high_input_option) *
                             d.high_input_ref_voltage;
        if (drive_option > hp_drive_upper_limit) {
            USBSerial.printf(
                "Cannot set voltage to (%f,%f) v signal %d > (safe) high limit "
                "%d/%d (%f%%)\n",
                low_voltage, high_voltage, drive_option, hp_drive_upper_limit,
                d.dac_high_input_option,
                float(hp_drive_upper_limit) * 100.0f /
                    float(d.dac_high_input_option));
        } else {
            USBSerial.printf(
                "Cannot set voltage to (%f,%f) v signal %d < (safe) low limit "
                "%d/%d (%f%%)\n",
                low_voltage, high_voltage, drive_option, lp_drive_lower_limit,
                d.dac_high_input_option,
                float(lp_drive_lower_limit) * 100.0f /
                    float(d.dac_high_input_option));
        }
        return false;
    }
    return set_dac_voltage(drive_option, set_eeprom);
}

bool set_safe_drive(uint32_t option, pump_driver_details d = pump_details,
                    bool set_eeprom = false) {
    if (option > d.dac_high_input_option) {
        USBSerial.printf("Cannot set input %d > high limit %d\n", option, d.dac_high_input_option);
        return false;
    }
    // special case 0 is always ok (turn off)
    if (option <= 0) {
        bool result = set_dac_voltage(0, set_eeprom);
        USBSerial.printf("set_safe_drive(%d,%d) returned %d\n", (int)0, (int)set_eeprom, (int)result);
        return result;
    }
    // determine safe limits
    uint32_t hp_drive_upper_limit =
        (d.dac_high_input_option * d.high_voltage) / d.high_input_ref_voltage;
    uint32_t lp_drive_lower_limit =
        (d.dac_high_input_option * d.low_voltage) / d.low_input_ref_voltage;
    if (option > hp_drive_upper_limit || option < lp_drive_lower_limit) {
        float low_voltage  = float(option) / float(d.dac_high_input_option) *
                             d.low_input_ref_voltage;
        float high_voltage = float(option) / float(d.dac_high_input_option) *
                             d.high_input_ref_voltage;
        if (option > hp_drive_upper_limit) {
            USBSerial.printf(
                "Cannot set voltage to (%f,%f) v signal %d > (safe) high limit "
                "%d/%d (%f%%)\n",
                low_voltage, high_voltage, option, hp_drive_upper_limit,
                d.dac_high_input_option,
                float(hp_drive_upper_limit) * 100.0f /
                    float(d.dac_high_input_option));
        } else {
            USBSerial.printf(
                "Cannot set voltage to (%f,%f) v signal %d < (safe) low limit "
                "%d/%d (%f%%)\n",
                low_voltage, high_voltage, option, lp_drive_lower_limit,
                d.dac_high_input_option,
                float(lp_drive_lower_limit) * 100.0f /
                    float(d.dac_high_input_option));
        }
        return false;
    }
    bool result = set_dac_voltage(option, set_eeprom);
    USBSerial.printf("set_safe_drive(%d,%d) returned %d\n", (int)option, (int)set_eeprom, (int)result);
    return result;
}

void stop_infusion(infusion& infu, bool force = false) {
    if(set_safe_drive(0,pump_details,true)) {
        if (!force)
            infu.status_flag = 0;
    }
    serialize_infusion_plan(infu);
}

void resume_infusion(infusion& infu) {
    //USBSerial.println("TODO: Resume command not implemented");
    serialize_infusion_plan(infu);
}

float infusion_total_running_time(const infusion& infu) {
    /* Calculate total time and store to millisecond precision */
    float seconds = 0.0f;
    for (uint32_t i = 0; i < qvpump::infusion_rate_count; i++) {
        seconds += infu.plan.planned_times[i];
    }
    return seconds;
}

void start_infusion(infusion& infu) {
    /* Calculate total time and store to millisecond precision */
    float seconds = infusion_total_running_time(infu);

    /* Status flag indicates which stage of the infusion plan we're on, 0 is
     * off*, 1 is the first stage etc... */
    uint32_t status = infu.status_flag;

    /* Set overall timers */
    infu.total_time_milliseconds     = seconds * 1000.0f;
    infu.remaining_time_milliseconds = infu.total_time_milliseconds;

    infu.status_flag = 1;
    /* Call the timer's millis() function for a starting point */
    infu.timer.since_last_millis();
    /* Set the DAC's voltage using the plan, we do not save values to eeprom
     * (DAC has memory that restores on reboot (potentially useful for resuming
     * operation))*/
    if(!set_safe_drive(infu.plan.planned_indexs[infu.status_flag - 1]))
        infu.status_flag = status;

    serialize_infusion_plan(infu);
}

void step_infusion(infusion& infu) {
    if (infu.status_flag > 0 && infu.status_flag <= qvpump::infusion_rate_count) {
        /* Count down timer, get time since last step / start */
        auto delta = infu.timer.since_last_millis();
        if (delta > infu.remaining_time_milliseconds) {
            //infu.status_flag                 = qvpump::infusion_rate_count + 1;
            //infu.remaining_time_milliseconds = 0;
            //force a stop
            stop_infusion(infu,true);
            return;
        } else {
            infu.remaining_time_milliseconds -= delta;
        }

        /* Flip time remaining to time spent */
        uint32_t time_spent_ms =
            infu.total_time_milliseconds - infu.remaining_time_milliseconds;

        /* NOTE: we could prefix sum the times so that we don't need to scan to
         * calculate these values */
        float seconds = 0.0f;
        for (uint32_t i = 0;
             i < qvpump::infusion_rate_count && i < infu.status_flag; i++) {
            seconds += infu.plan.planned_times[i];
        }

        /* Check if we've passed the current stage */
        if (time_spent_ms >= (seconds * 1000.f)) {
            uint32_t status = infu.status_flag;
            infu.status_flag += 1;
            if (infu.status_flag > qvpump::infusion_rate_count) {
                infu.remaining_time_milliseconds = 0;
                // force a stop
                stop_infusion(infu,true);
                return;
            }
            if(!set_safe_drive(infu.plan.planned_indexs[infu.status_flag - 1]))
                infu.status_flag = status;
        }
    }
}

AppQRCode::AppQRCode() : timer(nullptr) {
    /* Lop off device rates */
    for (uint32_t i = 0; i < device_rate_array.size(); i++) {
        float v = ((float)i * pump_details.high_input_ref_voltage) / (float)pump_details.dac_high_input_option;
        if (v < pump_details.low_voltage) {
            device_rate_array[i] = {0.0f, 60.0f};
        } else if (v > pump_details.high_voltage) {
            device_rate_array[i] = device_rate_array[i-1];
        }
    }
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

    for (uint32_t i = 0; i < View.ui.component_name.size(); i++) {
        lv_label_set_text_static(View.ui.component_name[i], "--- Component ---");
    }
    for (uint32_t i = 0; i < View.ui.component_concentration.size(); i++) {
        lv_label_set_text_static(View.ui.component_concentration[i], "?/ml");
    }
    for (uint32_t i = 0; i < View.ui.component_amount.size(); i++) {
        lv_label_set_text_static(View.ui.component_amount[i], "ml");
    }

    /*
    lv_label_set_text(View.ui.medication_name, "=== ===");
    lv_label_set_text(View.ui.concentration, "Concentration");
    lv_label_set_text(View.ui.volume, "Volume");
    */
    lv_label_set_text(View.ui.total_time, "hh:mm:ss");
    lv_label_set_text(View.ui.running_time, "hh:mm:ss");
    lv_label_set_text(View.ui.remaining_time, "hh:mm:ss");

    AttachEvent(_root);
    AttachEvent(View.ui.imgbtn_home, LV_EVENT_CLICKED);
    AttachEvent(View.ui.imgbtn_next, LV_EVENT_CLICKED);
    AttachEvent(View.ui.btn_top_center, LV_EVENT_CLICKED);

    AttachEvent(View.ui.btn_confirm_start, LV_EVENT_CLICKED);
    AttachEvent(View.ui.btn_reject_stop, LV_EVENT_CLICKED);

    Model.TickSave = Model.GetData();

    //USBSerial.println("exiting onViewLoad");
}

void AppQRCode::onViewDidLoad() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewDidLoad");
}

void AppQRCode::onBadMsgpack() {
    for (uint32_t i = 0; i < View.ui.component_name.size(); i++) {
        lv_label_set_text_static(View.ui.component_name[i], "--- Component ---");
    }
    for (uint32_t i = 0; i < View.ui.component_concentration.size(); i++) {
        lv_label_set_text_static(View.ui.component_concentration[i], "?/ml");
    }
    for (uint32_t i = 0; i < View.ui.component_amount.size(); i++) {
        lv_label_set_text_static(View.ui.component_amount[i], "ml");
    }
    lv_label_set_text_static(View.ui.all_volume, "? ml");
    lv_label_set_text_static(View.ui.total_time, "hh:mm:ss");
    lv_label_set_text_static(View.ui.running_time, "hh:mm:ss");
    lv_label_set_text_static(View.ui.remaining_time, "hh:mm:ss");
}

void AppQRCode::onViewWillAppear() {
    LV_LOG_USER(__func__);
    timer = lv_timer_create(onTimerUpdate, 30, this);

    // Immediately failover to zero
    stop_infusion(current_infusion,true);

    const char* msgpack_ptr = (const char*)priv.Stash.ptr;
    //USBSerial.printf("Entering nlohmann::json::from_msgpack %p [%d]\n", msgpack_ptr, priv.Stash.size);
    float f;
    std::string &s = update_scratch_buffer;

    if (msgpack_ptr && priv.Stash.size) {
        auto msg = nlohmann::json::from_msgpack(
            msgpack_ptr, msgpack_ptr + priv.Stash.size, true, false);

        //USBSerial.printf("Exiting nlohmann::json::from_msgpack %p [%d]\n", msgpack_ptr, priv.Stash.size);
        //s = msg.dump();
        //USBSerial.println(s.c_str());

        if (!msg.contains("m")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing medication field");
            USBSerial.println("QRCode missing medication field");
            onBadMsgpack();
            return;
        } 
        if (!msg.contains("c")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing concentration field");
            USBSerial.println("QRCode missing concentration field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("cu")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing concentration unit field");
            USBSerial.println("QRCode missing concentration unit field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("v")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing volume field");
            USBSerial.println("QRCode missing volume field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("vu")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing volume unit field");
            USBSerial.println("QRCode missing volume unit field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("e")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing dub field");
            USBSerial.println("QRCode missing dub field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("a")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing total volume field");
            USBSerial.println("QRCode missing total volume field");
            onBadMsgpack();
            return;
        }
        if (!msg.contains("au")) {
            lv_label_set_text_static(View.ui.debug_message, "QRCode missing total volume unit field");
            USBSerial.println("QRCode missing total volume unit field");
            onBadMsgpack();
            return;
        }
        if (msg.contains("t")) {
            auto medication = msg["m"];
            auto concentration = msg["c"];
            auto concentration_unit = msg["cu"];
            auto volume = msg["v"];
            auto volume_unit = msg["vu"];

            auto expiry = msg["e"];
            auto all_amount = msg["a"];
            auto all_amount_unit = msg["au"];
            auto time = msg["t"];
            if (!medication.is_array()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode medication was not an array");
                USBSerial.println("QRCode medication was not an array");
                onBadMsgpack();
                return;
            }
            if (!concentration.is_array()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode concentration was not an array");
                USBSerial.println("QRCode concentration was not an array");
                onBadMsgpack();
                return;
            }
            if (!concentration_unit.is_array()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode concentration unit was not an array");
                USBSerial.println("QRCode concentration unit was not an array");
                onBadMsgpack();
                return;
            }
            if (!volume.is_array()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode volume was not an array");
                USBSerial.println("QRCode volume was not an array");
                onBadMsgpack();
                return;
            }
            if (!volume_unit.is_array()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode volume unit was not an array");
                USBSerial.println("QRCode volume unit was not an array");
                onBadMsgpack();
                return;
            }
            if (!expiry.is_number()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode expiry was not a number");
                USBSerial.println("QRCode expiry was not a number");
                onBadMsgpack();
                return;
            }
            if (!all_amount.is_number()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode total volume was not a number");
                USBSerial.println("QRCode total volume was not a number");
                onBadMsgpack();
                return;
            }
            if (!all_amount_unit.is_string()) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode total volume unit was not text");
                USBSerial.println("QRCode total volume unit was not text");
                onBadMsgpack();
                return;
            }

            //lv_point_t p[View.ui.component_name.size()];
            //_lv_txt_ap_proc(my_str, ctx_text);
            //_lv_txt_get_size(&p, ctxi_text, my_font, 0, 0, LV_COORD_MAX, LV_TXT_FLAG_EXPAND);

            uint32_t mc = 0;
            uint32_t cc = 0;
            uint32_t vc = 0;
            #if 0
            for (auto &item : medication) {
                USBSerial.printf("m %d\n", mc);
                if (!item.is_string()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode medication was not text");
                    USBSerial.println("QRCode medication was not text");
                    onBadMsgpack();
                    return;
                }
                if (mc < View.ui.component_name.size()) {
                    //lv_label_set_text_fmt(View.ui.component_name[mc], "%s", );
                    USBSerial.println("Processing component name");
                    item.get_to(s);
                    lv_label_set_text(View.ui.component_name[mc], s.c_str());
                    //lv_text_get_width()
                    //_lv_text_ap_proc(s.c_str(), )
                    //lv_label_get_letter_on()
                    //lv_label_get
                    //_lv_txt_ap_proc(my_str, ctx_text);
                    //_lv_txt_get_size(&p, ctxi_text, my_font, 0, 0, LV_COORD_MAX, LV_TXT_FLAG_EXPAND);
                } else {
                    lv_label_set_text_static(View.ui.debug_message, "Too many items to display*");
                    USBSerial.println("Too many items to display*");
                }
                mc += 1;
            }
            #endif

            USBSerial.println("Processing concentrations");
            auto mit = medication.begin();
            auto mite = medication.end();
            auto cit = concentration.begin();
            auto cit2 = concentration_unit.begin();
            auto cite = concentration.end();
            auto cite2 = concentration_unit.end();
            for (;mit != mite && cit != cite && cit2 != cite2;mit++,cit++,cit2++) {
                USBSerial.printf("c %d\n", cc);
                auto &med = mit.value();
                auto &num = cit.value();
                auto &str = cit2.value();
                if (!med.is_string()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode medication was not a string");
                    USBSerial.println("QRCode medication was not a string");
                    onBadMsgpack();
                    return;
                }
                if (!num.is_number()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode concentration was not a number");
                    USBSerial.println("QRCode concentration was not a number");
                    onBadMsgpack();
                    return;
                }
                if (!str.is_string()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode concentration was not a string");
                    USBSerial.println("QRCode concentration was not a string");
                    onBadMsgpack();
                    return;
                }
                
                if (cc < View.ui.component_concentration.size()) {
                    //lv_label_set_text_fmt(View.ui.component_name[mc], "%s", );
                    USBSerial.println("Processing concentration");
                    med.get_to(update_scratch_buffer1);
                    str.get_to(s);
                    num.get_to(f);
                    uint32_t fixed = f;
                    uint32_t fixed2 = ((uint32_t)(f*100.0f)) % 100;
                    lv_label_set_text_fmt(View.ui.component_name[mc], "%s %d.%02d %s", update_scratch_buffer1.c_str(), fixed, fixed2, s.c_str());

                } else {
                    USBSerial.println("Too many items to display*");
                    lv_label_set_text_static(View.ui.debug_message, "Too many items to display*");
                }
                mc += 1;
                cc += 1;
            }
            if (mit != mite || cit != cite || cit2 != cite2) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode concentration and unit count mismatched");
                onBadMsgpack();
                return;
            }
            if (mc != cc) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode component count and concentration count mismatched");
                onBadMsgpack();
                return;
            }

            USBSerial.println("Processing amounts");
            auto vit = volume.begin();
            auto vit2 = volume_unit.begin();
            auto vite = volume.end();
            auto vite2 = volume_unit.end();
            for (;vit != vite && vit2 != vite2;vit++,vit2++) {
                USBSerial.printf("v %d\n", vc);
                auto &num = vit.value();
                auto &str = vit2.value();
                if (!num.is_number()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode volume was not a number");
                    USBSerial.println("QRCode volume was not a number");
                    onBadMsgpack();
                    return;
                }
                if (!str.is_string()) {
                    lv_label_set_text_static(View.ui.debug_message, "QRCode volume was not a string");
                    USBSerial.println("QRCode volume was not a string");
                    onBadMsgpack();
                    return;
                }
                if (vc < View.ui.component_amount.size()) {
                    //lv_label_set_text_fmt(View.ui.component_name[mc], "%s", );
                    USBSerial.println("Processing amount");
                    str.get_to(s);
                    float r;
                    num.get_to(r);
                    uint32_t fixed = r;
                    uint32_t fixed2 = ((uint32_t)(r*100.0f))%100;
                    lv_label_set_text_fmt(View.ui.component_amount[vc], "%d.%02d %s", fixed, fixed2, s.c_str());
                } else {
                    lv_label_set_text_static(View.ui.debug_message, "Too many items to display*");
                    USBSerial.println("Too many items to display*");
                }
                vc += 1;
            }
            if (vit != vite || vit2 != vite2) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode concentration and unit count mismatched");
                USBSerial.println("QRCode concentration and unit count mismatched");
                onBadMsgpack();
                return;
            }
            if (mc != vc) {
                lv_label_set_text_static(View.ui.debug_message, "QRCode component count and volume count mismatched");
                USBSerial.println("QRCode component count and volume count mismatched");
                onBadMsgpack();
                return;
            }
            
            USBSerial.println("Processing amount");
            qvpump::infusion_rate target_rate;
            all_amount.get_to(target_rate.liters);
            uint32_t fixed = target_rate.liters;
            uint32_t fixed2 = ((uint32_t)(target_rate.liters*100.0f))%100;
            all_amount_unit.get_to(s);
            lv_label_set_text_fmt(View.ui.all_volume, "%d.%02d %s", fixed, fixed2, s.c_str());

            //TODO: modify given unit, provided in mL
            target_rate.liters /= 1000.0f; 
            time.get_to(target_rate.seconds);

            next_infusion.plan =
                    qvpump::create_infusion_plan(target_rate, device_rates);
            
            f = infusion_total_running_time(next_infusion);
            next_infusion.total_time_milliseconds = f * 1000.0f;
            next_infusion.remaining_time_milliseconds =
                next_infusion.total_time_milliseconds;

            uint32_t seconds = f;
            uint32_t minutes = seconds / 60;
            seconds = seconds % 60;
            uint32_t hours   = minutes / 60;
            minutes = minutes % 60;
            s.clear();
            if (hours) {
                if (hours > 9) {
                    if (hours > 99) {
                        s.append("99:");
                    } else {
                        s.push_back(char(hours / 10) + '0');
                        s.push_back(char(hours % 10) + '0');
                        s.push_back(':');
                    }
                } else {
                    s.append("0");
                    s.push_back((char)hours + '0');
                    s.push_back(':');
                }
            }
            
            lv_label_set_text_fmt(View.ui.running_time, "%s%02d:%02d",
                                    s.c_str(), minutes, seconds);
            lv_label_set_text_fmt(View.ui.remaining_time, "%s%02d:%02d",
                                    s.c_str(), minutes, seconds);

            /* Now do all time label */

            seconds = target_rate.seconds;
            minutes = seconds / 60;
            seconds = seconds % 60;
            hours   = minutes / 60;
            minutes = minutes % 60;
            s.clear();
            if (hours) {
                if (hours > 9) {
                    if (hours > 99) {
                        s.append("99:");
                    } else {
                        s.push_back(char(hours / 10) + '0');
                        s.push_back(char(hours % 10) + '0');
                        s.push_back(':');
                    }
                } else {
                    s.append("0");
                    s.push_back((char)hours + '0');
                    s.push_back(':');
                }
            }

            lv_label_set_text_fmt(View.ui.total_time, "%s%02d:%02d",
                        s.c_str(), minutes, seconds);

            //DateTime t;
            tm to;
            //to.tm_sec;
            //localtime()
            uint64_t t;
            time_t iso_timer;
            char timer_buf[64];
            timer_buf[0] = 'B';
            timer_buf[1] = 'U';
            timer_buf[2] = 'D';
            timer_buf[3] = ':';
            timer_buf[4] = ' ';
            expiry.get_to(t);
            iso_timer = t / 1000; //time_t is in seconds, provided milliseconds
            gmtime_r(&iso_timer,&to);
            //localtime_r(&iso_timer,&to);
            //asctime_r(&to, timer_buf);
            strftime(timer_buf+5,32,"%a %b %e %Y",&to); //%cf
            timer_buf[63]=0;
            //m5::RTC8563_Class rtc;
            //rtc.setDate();
            lv_label_set_text(View.ui.expiry_time, timer_buf);
        } else {
            onBadMsgpack();
            //auto medications = medication.get<>();
        }
            

        #if 0
        if (msg.contains("m") && msg.contains("c") && msg.contains("cu") &&
            msg.contains("d") && msg.contains("dc") && msg.contains("du") &&
            msg.contains("e") && msg.contains("v") && msg.contains("t")) {
            auto medication         = msg["m"];
            auto concentration      = msg["c"];
            auto concentration_unit = msg["cu"];

            auto dilutant               = msg["d"];
            auto dilutant_concentration = msg["dc"];
            auto dilutant_unit          = msg["du"];

            auto beyond_use_date        = msg["e"];

            auto volume             = msg["v"];
            auto time               = msg["t"];

            /* TODO: Cleanup copies */
            //USBSerial.println("Unpacked nlohmann::json::from_msgpack");
            //USBSerial.println(msg.dump().c_str());
            if (medication.is_string() && concentration.is_number() && concentration_unit.is_string() &&
                dilutant.is_string() && dilutant_concentration.is_number() && dilutant_unit.is_string()
                && volume.is_number() && time.is_number() && beyond_use_date.is_number()) {
                //USBSerial.println("Message recognized");
                //USBSerial.flush();
                // std::string medication_name;
                std::string &s = update_scratch_buffer;
                float f;
                double d;
                int64_t i64;
                uint64_t u64;
                int32_t i32;
                uint32_t u32;
                medication.get_to(s);
                lv_label_set_text(View.ui.medication_name, s.c_str());
                next_infusion.medication = s;

                if (concentration.is_number_unsigned()) {
                    //USBSerial.println("concentration.is_number_unsigned");
                    //USBSerial.flush();
                    // concentration.get_to(u32);
                    u64 = concentration.get<uint64_t>();
                    f   = u64;
                    d   = u64;
                } else if (concentration.is_number_integer()) {
                    //USBSerial.println("concentration.is_number_integer");
                    //USBSerial.flush();
                    // concentration.get_to(i32);
                    i64 = concentration.get<int64_t>();
                    f   = i64;
                    d   = i64;
                } else if (concentration.is_number_float()) {
                    //USBSerial.println("concentration.float");
                    //USBSerial.flush();
                    // concentration.get_to(f);
                    d = concentration.get<double>();
                    f = d;
                }
                next_infusion.concentration = d;
                concentration_unit.get_to(s);
                next_infusion.concentration_unit = s;

                //USBSerial.println("View.ui.concentration");
                //USBSerial.flush();
                lv_label_set_text_fmt(View.ui.concentration, "%d (%s)", (int)d,
                                      s.c_str());

                if (volume.is_number_unsigned()) {
                    //USBSerial.println("volume.is_number_unsigned");
                    //USBSerial.flush();
                    // volume.get_to(u32);
                    u64 = volume.get<uint64_t>();
                    f   = u64;
                    d   = u64;
                } else if (volume.is_number_integer()) {
                    //USBSerial.println("volume.is_number_integer");
                    //USBSerial.flush();
                    // volume.get_to(i32);
                    i64 = volume.get<int64_t>();
                    f   = i64;
                    d   = i64;
                } else if (volume.is_number_float()) {
                    //USBSerial.println("volume.float");
                    //USBSerial.flush();
                    // volume.get_to(f);
                    d = volume.get<double>();
                    f = d;
                }

                //USBSerial.println("View.ui.volume");
                lv_label_set_text_fmt(View.ui.volume, "%d (ml)", (int)d);

                qvpump::infusion_rate target_rate;
                target_rate.liters = d / 1000.0;  // provided in mL

                if (time.is_number_unsigned()) {
                    //USBSerial.println("time.is_number_unsigned");
                    //USBSerial.flush();
                    // time.get_to(u32);
                    u64 = time.get<uint64_t>();
                    i64 = u64;
                    f   = u64;
                    d   = u64;
                } else if (time.is_number_integer()) {
                    //USBSerial.println("time.is_number_integer");
                    //USBSerial.flush();
                    // time.get_to(i32);
                    i64 = time.get<int64_t>();
                    u64 = i64;
                    f   = i64;
                    d   = i64;
                } else if (time.is_number_float()) {
                    //USBSerial.println("time.float");
                    //USBSerial.flush();
                    // time.get_to(f);
                    d   = time.get<double>();
                    f   = d;
                    i64 = d;
                    u64 = i64;
                }

                size_t seconds      = d;
                target_rate.seconds = d;

                size_t minutes = seconds / 60;
                seconds        = seconds % 60;
                size_t hours   = minutes / 60;
                minutes        = minutes % 60;
                s.clear();
                if (hours) {
                    if (hours > 9) {
                        if (hours > 99) {
                            s.append("99");
                        } else {
                            s.push_back(char(hours / 10) + '0');
                            s.push_back(char(hours % 10) + '0');
                        }
                    } else {
                        s.append("0");
                        s.push_back((char)hours + '0');
                    }
                }
                /* Set from the label */
                lv_label_set_text_fmt(View.ui.total_time, "%s:%02d:%02d",
                                      s.c_str(), minutes, seconds);

                //USBSerial.printf("%d (ml) over %d (s)\n", (int)(target_rate.liters * 1000.0), (int)target_rate.seconds);
                next_infusion.plan =
                    qvpump::create_infusion_plan(target_rate, device_rates);
                
                f = infusion_total_running_time(next_infusion);
                next_infusion.total_time_milliseconds = f * 1000.0f;
                next_infusion.remaining_time_milliseconds =
                    next_infusion.total_time_milliseconds;

                seconds = f;
                minutes = seconds / 60;
                seconds = seconds % 60;
                hours   = minutes / 60;
                minutes = minutes % 60;
                s.clear();
                if (hours) {
                    if (hours > 9) {
                        if (hours > 99) {
                            s.append("99");
                        } else {
                            s.push_back(char(hours / 10) + '0');
                            s.push_back(char(hours % 10) + '0');
                        }
                    } else {
                        s.append("0");
                        s.push_back((char)hours + '0');
                    }
                }
                
                
                lv_label_set_text_fmt(View.ui.running_time, "%s:%02d:%02d",
                                      s.c_str(), minutes, seconds);
                lv_label_set_text_fmt(View.ui.remaining_time, "%s:%02d:%02d",
                                      s.c_str(), minutes, seconds);
                // next_infusion
            } else {
                //USBSerial.println("Message unrecognized");
                if (!medication.is_string()) {
                    //USBSerial.println("Medication was not a string");
                }
                if (!concentration.is_number()) {
                    //USBSerial.println("Concentration was not a number");
                }
                if (!concentration_unit.is_string()) {
                    //USBSerial.println("Concentration unit was not a string");
                }
                if (!volume.is_number()) {
                    //USBSerial.println("Volume was not a number");
                }
                if (!time.is_number()) {
                    //USBSerial.println("Time was not a number");
                }
            }
        } else {
            lv_label_set_text(View.ui.medication_name, "Unexpected Data");
            lv_label_set_text(View.ui.concentration, s.c_str());
            lv_label_set_text(View.ui.volume, "=     =");
            lv_label_set_text(View.ui.total_time, "=     =");
            lv_label_set_text(View.ui.remaining_time, "=== ===");
        }
        #endif
    } else {
        //USBSerial.printf("No QRCode data  %p [%d]\n", msgpack_ptr, priv.Stash.size);
        /* Initialize */
        /*
        lv_label_set_text(View.ui.medication_name, "--- ---");
        lv_label_set_text(View.ui.concentration, "Concentration");
        lv_label_set_text(View.ui.volume, "Volume");
        lv_label_set_text(View.ui.total_time, "hh:mm:ss");
        lv_label_set_text(View.ui.remaining_time, "hh:mm:ss");
        */
    }
    //USBSerial.println("exiting onViewWillAppear");
}

void AppQRCode::onViewDidAppear() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewDidAppear");
}

void AppQRCode::onViewWillDisappear() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewWillDisappear");
}

void AppQRCode::onViewDidDisappear() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewDidDisappear");
    lv_timer_del(timer);
}

void AppQRCode::onViewUnload() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewUnload");
    View.Delete();
}

void AppQRCode::onViewDidUnload() {
    LV_LOG_USER(__func__);
    //USBSerial.println("exiting onViewDidUnload");
}

void AppQRCode::AttachEvent(lv_obj_t* obj, lv_event_code_t code) {
    lv_obj_set_user_data(obj, this);
    lv_obj_add_event_cb(obj, onEvent, code, this);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
}

void AppQRCode::Update() {
    step_infusion(current_infusion);
    
    /* Current infusion is running, update timer */
    if (current_infusion.status_flag > 0) {
        size_t seconds = current_infusion.remaining_time_milliseconds / 1000;
        size_t minutes = seconds / 60;
        seconds        = seconds % 60;
        size_t hours   = minutes / 60;
        minutes        = minutes % 60;
        update_scratch_buffer.clear();
        if (hours) {
            if (hours > 9) {
                if (hours > 99) {
                    update_scratch_buffer.append("99");
                } else {
                    update_scratch_buffer.push_back(char(hours / 10) + '0');
                    update_scratch_buffer.push_back(char(hours % 10) + '0');
                }
            } else {
                update_scratch_buffer.append("0");
                update_scratch_buffer.push_back((char)hours + '0');
            }
        }
        lv_label_set_text_fmt(View.ui.remaining_time, "%s:%02d:%02d", update_scratch_buffer.c_str(),
                              minutes, seconds);
        /*
        seconds = current_infusion.total_time_milliseconds / 1000;
        minutes = seconds / 60;
        seconds = seconds % 60;
        hours   = minutes / 60;
        minutes = minutes % 60;
        update_scratch_buffer.clear();
        if (hours) {
            if (hours > 9) {
                if (hours > 99) {
                    update_scratch_buffer.append("+99:");
                } else {
                    update_scratch_buffer.push_back(char(hours / 10) + '0');
                    update_scratch_buffer.push_back(char(hours % 10) + '0');
                    update_scratch_buffer.push_back(':');
                }
            } else {
                update_scratch_buffer.append(" ");
                update_scratch_buffer.push_back((char)hours + '0');
                update_scratch_buffer.append(":");
            }
        }
        lv_label_set_text_fmt(View.ui.total_time, "%s:%02d:%02d",
                                update_scratch_buffer.c_str(), minutes, seconds);    
        */              
    }
    
    if (dac_connected()) {
        //lv_obj_add_flag(View.ui.dac_disconnected_signal, LV_OBJ_FLAG_HIDDEN);
        //lv_obj_clear_flag(View.ui.dac_connected_signal, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_bg_color(View.ui.dac_connected_signal, lv_color_hex(0x2a9c52), LV_PART_MAIN);
    } else {
        //lv_obj_add_flag(View.ui.dac_connected_signal, LV_OBJ_FLAG_HIDDEN);
        //lv_obj_clear_flag(View.ui.dac_disconnected_signal, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_bg_color(View.ui.dac_connected_signal, lv_color_hex(0xe95a6f), LV_PART_MAIN);
    }
    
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
        }
    } else {
        if (code == LV_EVENT_CLICKED) {
            // instance->_Manager->Pop();
            if (obj == instance->View.ui.imgbtn_home) {
                M5.Speaker.playWav(
                    (const uint8_t*)ResourcePool::GetWav("select_0_5s"), ~0u, 1,
                    1);
                instance->_Manager->Replace("Pages/AppCamera");
            } else if (obj == instance->View.ui.imgbtn_next) {
                //USBSerial.println("AppCamera -> AppMic\r\n");
                instance->_Manager->Replace("Pages/AppMic");
            } else if (obj == instance->View.ui.btn_confirm_start) {
                //USBSerial.println("Starting Infusion");

                if (current_infusion.status_flag == 0 ||
                    current_infusion.status_flag > 2) {
                    current_infusion = next_infusion;
                    start_infusion(current_infusion);
                    if (current_infusion.status_flag > 0) {
                        lv_label_set_text(instance->View.ui.debug_message, "Infusion Started");
                        //USBSerial.println("Infusion Started");
                    } else {
                        lv_label_set_text(instance->View.ui.debug_message, "Failed to start infusion");
                        //USBSerial.println("Failed to start infusion");
                    }
                } else {
                    // start_infusion(current_infusion);
                    lv_label_set_text(instance->View.ui.debug_message, "Infusion already in progress");
                    //USBSerial.println("Cannot start an infusion while another is running!");
                }
            } else if (obj == instance->View.ui.btn_reject_stop) {
                lv_label_set_text(instance->View.ui.debug_message, "Infusion Stopped");
                //USBSerial.println("Stopping Infusion");
                stop_infusion(current_infusion);
            }
        }
    }
}
