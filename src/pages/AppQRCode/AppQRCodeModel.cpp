#include "AppQRCodeModel.h"

using namespace Page;

uint32_t AppQRCodeModel::GetData() {
    return lv_tick_get();
}
