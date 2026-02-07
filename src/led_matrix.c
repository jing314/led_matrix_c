#include <opt.h>
#include "led_matrix.h"

bool register_led_one(LedMatrixList *self, int led_id, int register_address_x, int register_address_y){
    if(register_address_x < 0 || register_address_x >= LED_MATRIX_WIDTH || register_address_y < 0 || register_address_y >= LED_MATRIX_WIDTH){
        return false;
    }
    self->register_address[register_address_x][register_address_y] = led_id;
    return true;
}

bool deregister_led_one(LedMatrixList *self, int led_id, int register_address_x, int register_address_y){
    if(register_address_x < 0 || register_address_x >= LED_MATRIX_WIDTH || register_address_y < 0 || register_address_y >= LED_MATRIX_WIDTH){
        return false;
    }
    if(self->register_address[register_address_x][register_address_y] != led_id){
        return false;
    }
    self->register_address[register_address_x][register_address_y] = -1; 
    return true;
}

bool register_led_all(LedMatrixList *self, int led_id){
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            self->register_address[i][j] = led_id;
        }
    }
    return true;
}

bool deregister_led_all(LedMatrixList *self){
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            self->register_address[i][j] = -1; 
        }
    }
    return true;
}

bool set_led_status(LedMatrixList *self, int register_address_x, int register_address_y, LedStatus status){
    if(register_address_x < 0 || register_address_x >= LED_MATRIX_WIDTH || register_address_y < 0 || register_address_y >= LED_MATRIX_WIDTH){
        return false;
    }
    self->led_status[register_address_x][register_address_y] = status;
    return true;
}

bool set_all_led_status(LedMatrixList *self, LedStatus status){
    for(int i = 0; i < LED_MATRIX_WIDTH; i++){
        for(int j = 0; j < LED_MATRIX_WIDTH; j++){
            self->led_status[i][j] = status;
        }
    }
    return true;
}

bool update_all_led(LedMatrixList *self){
    for(int i = 0; i < LED_MATRIX_WIDTH; i++){
        for(int j = 0; j < LED_MATRIX_WIDTH; j++){
            int led_id = self->register_address[i][j];
            LedStatus status = self->led_status[i][j];
            if(led_id != -1){
                if(self->control_opt != NULL ){
                    if (self->control_opt->set_brightness != NULL)
                        self->control_opt->set_brightness(led_id, status.brightness);
                    if (self->control_opt->set_color != NULL)   
                        self->control_opt->set_color(led_id, status.R, status.G, status.B);
                }else{
                    return false;
                }
        }
        }
    }
    return true;
}

bool update_one_led(LedMatrixList *self, int register_address_x, int register_address_y){
    if(register_address_x < 0 || register_address_x >= LED_MATRIX_WIDTH || register_address_y < 0 || register_address_y >= LED_MATRIX_WIDTH){
        return false;
    }
    int led_id = self->register_address[register_address_x][register_address_y];
    LedStatus status = self->led_status[register_address_x][register_address_y];
    if(led_id != -1){
        if(self->control_opt != NULL ){
            if (self->control_opt->set_brightness != NULL)
                self->control_opt->set_brightness(led_id, status.brightness);
            if (self->control_opt->set_color != NULL)   
                self->control_opt->set_color(led_id, status.R, status.G, status.B);
        }else{
            return false;
        }
    }
    return true;
}

bool create_led_matrix(struct LedMatrixManage *self, int matrix_id){
    LedMatrixList *new_matrix = (LedMatrixList *)malloc(sizeof(LedMatrixList));
    if(new_matrix == NULL){
        return false;
    }
    new_matrix->register_one = register_led_one;
    new_matrix->deregister_one = deregister_led_one;
    new_matrix->register_all = register_led_all;
    new_matrix->deregister_all = deregister_led_all;

    new_matrix->deregister_all(new_matrix);

    new_matrix->matrix_id = matrix_id;
    new_matrix->next = self->matrix_list_head;
    self->matrix_list_head = new_matrix;
    return true;
}

bool delete_led_matrix(struct LedMatrixManage *self, int matrix_id){
    LedMatrixList *current = self->matrix_list_head;
    LedMatrixList *previous = NULL;
    while(current != NULL){
        if(current->matrix_id == matrix_id){
            if(previous == NULL){
                self->matrix_list_head = current->next;
            }else{
                previous->next = current->next;
            }
            free(current);
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

bool register_effect_function(struct LedMatrixManage*self,const char *effect_name, func_ptr effect_function){
    LedEffectFunc *new_effect = (LedEffectFunc *)malloc(sizeof(LedEffectFunc));
    if(new_effect == NULL){
        return false;
    }
    strncpy(new_effect->effect_name, effect_name, sizeof(new_effect->effect_name) - 1);
    new_effect->effect_name[sizeof(new_effect->effect_name) - 1] = '\0';

    new_effect->effect_function = effect_function;
    new_effect->next = self->effect_funcs_head;
    self->effect_funcs_head = new_effect;
    return true;
}

bool unregister_effect_function(struct LedMatrixManage*self,const char *effect_name){
    LedEffectFunc *current = self->effect_funcs_head;
    LedEffectFunc *previous = NULL;
    while(current != NULL){
        if(strcmp(current->effect_name, effect_name) == 0){
            if(previous == NULL){
                self->effect_funcs_head = current->next;
            }else{
                previous->next = current->next;
            }
            free(current);
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

bool execute_effect_function(struct LedMatrixManage*self,const char *effect_name){
    // Implementation for executing effect functions
    LedEffectFunc *current = self->effect_funcs_head;
    while(current != NULL){
        if(strcmp(current->effect_name, effect_name) == 0){
            return current->effect_function();
        }
        current = current->next;
    }
    return false;
}

LedMatrixManage *get_led_matrix_manage(void){
    static LedMatrixManage manage;
    static bool is_initialized = false;
    if(is_initialized){
        return &manage;
    }

    //初始化其他函数指针为NULL或默认实现
    manage.matrix_list_head = NULL;
    manage.create_matrix = create_led_matrix;
    manage.delete_matrix = delete_led_matrix;
    manage.effect_funcs_head = NULL;
    manage.register_effect_func = register_effect_function;
    manage.execute_effect_func = execute_effect_function;
    manage.unregister_effect_func = unregister_effect_function;
    is_initialized = true;
    return &manage;
}