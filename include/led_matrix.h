#include "opt.h"

#define LED_MATRIX_SIZE 8
#define LED_MATRIX_LENGTH 8
#define LED_MATRIX_WIDTH 8
typedef bool (*func_ptr)(void); 

typedef struct LedStatus{
    int brightness; //亮度范围0-100
    int R;          //颜色范围0-255
    int G;          //颜色范围0-255
    int B;          //颜色范围0-255
}LedStatus;

typedef struct LedMatrixList{
    int matrix_id;
    LedControlOpt *control_opt;
    int register_address[LED_MATRIX_WIDTH][LED_MATRIX_WIDTH];//8x8矩阵的寄存器地址
    bool (*register_one)(struct LedMatrixList *self, int led_id, int register_address_x, int register_address_y);   //注册单个灯珠
    bool (*deregister_one)(struct LedMatrixList *self, int led_id, int register_address_x, int register_address_y); //注销单个灯珠
    bool (*register_all)(struct LedMatrixList *self, int led_id);                                                   //默认注册函数,注册整个矩阵
    bool (*deregister_all)(struct LedMatrixList *self);                                                             //默认注销函数,注销整个矩阵
    LedStatus led_status[LED_MATRIX_WIDTH][LED_MATRIX_WIDTH]; //8x8矩阵的灯珠状态
    bool (*set_status)(struct LedMatrixList *self, int register_address_x, int register_address_y, LedStatus status); //设置单个灯珠状态的函数指针
    bool (*set_all_status)(struct LedMatrixList *self, LedStatus status); //设置整个矩阵状态的函数指针
    bool (*update_all)(struct LedMatrixList *self);      //更新矩阵状态的函数指针
    bool (*update_one)(struct LedMatrixList *self, int register_address_x, int register_address_y); //更新单个灯珠状态的函数指针
    struct LedMatrixList *next;
} LedMatrixList;

typedef struct LedEffectFunc{
    char effect_name[80];
    func_ptr effect_function;
    LedEffectFunc *next;
}LedEffectFunc;

typedef struct LedMatrixManage{
    LedMatrixList *matrix_list_head;
    bool (*create_matrix)(struct LedMatrixManage*self,int matrix_id);
    bool (*delete_matrix)(struct LedMatrixManage*self,int matrix_id);
    LedEffectFunc *effect_funcs_head;
    bool (*register_effect_func)(struct LedMatrixManage*self,const char *effect_name, func_ptr effect_function);
    bool (*execute_effect_func)(struct LedMatrixManage*self,const char *effect_name);
    bool (*unregister_effect_func)(struct LedMatrixManage*self,const char *effect_name);
}LedMatrixManage;