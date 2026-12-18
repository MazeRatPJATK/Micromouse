#include "../include/stmSpecific/StmMotors.hpp"


StmMotors::StmMotors(TIM_HandleTypeDef* htim4):htim4(htim4) {
    //TODO       
    HAL_TIM_PWM_Start(htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(htim4, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(htim4, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(htim4, TIM_CHANNEL_4);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);   // bridge enable
    __HAL_TIM_SET_AUTORELOAD(htim4, 999);
}

void StmMotors::powerEngines (float left, float right) {
   
    __HAL_TIM_SET_COMPARE(htim4, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(htim4, TIM_CHANNEL_4, right);
    __HAL_TIM_SET_COMPARE(htim4, TIM_CHANNEL_2, left);
    __HAL_TIM_SET_COMPARE(htim4, TIM_CHANNEL_1, 0);


}

std::array<float, 2> StmMotors::getPower() const {
    //TODO
    return {1, 1};
}