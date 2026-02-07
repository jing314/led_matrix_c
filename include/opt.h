#include <stdbool.h>
#include <stdlib.h>
//驱动方式需要多样化
typedef struct LedControlOpt{
    bool (*set_brightness)(int led_id, int brightness);//对所有灯珠的统一驱动,亮度范围0-100
    bool (*set_color)(int led_id, int R, int G, int B);//对所有灯珠的统一驱动，颜色范围0-255
} LedControlOpt;

