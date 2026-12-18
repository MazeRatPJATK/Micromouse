
#pragma once

#include "../Interfaces/IMotors.hpp"
#include "stm32f1xx_hal.h" 


class StmMotors : public IMotors {
public:
    StmMotors(TIM_HandleTypeDef* htim4);
    void powerEngines(float left, float right) override;
    std::array<float, 2> getPower() const override;     

private:
    TIM_HandleTypeDef* htim4;

};