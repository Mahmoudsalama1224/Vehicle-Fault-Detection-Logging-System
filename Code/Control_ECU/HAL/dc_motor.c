#include "dc_motor.h"
#include "gpio.h"
#include "control_config.h"

static const uint8 g_in1Port[DCMOTOR_COUNT] = {CTRL_MOTOR1_IN1_PORT_ID, CTRL_MOTOR2_IN1_PORT_ID};
static const uint8 g_in1Pin[DCMOTOR_COUNT] = {CTRL_MOTOR1_IN1_PIN_ID, CTRL_MOTOR2_IN1_PIN_ID};
static const uint8 g_in2Port[DCMOTOR_COUNT] = {CTRL_MOTOR1_IN2_PORT_ID, CTRL_MOTOR2_IN2_PORT_ID};
static const uint8 g_in2Pin[DCMOTOR_COUNT] = {CTRL_MOTOR1_IN2_PIN_ID, CTRL_MOTOR2_IN2_PIN_ID};

void DcMotor_Init(void)
{
    uint8 index;

    for (index = 0U; index < DCMOTOR_COUNT; index++)
    {
        GPIO_setupPinDirection(g_in1Port[index], g_in1Pin[index], PIN_OUTPUT);
        GPIO_setupPinDirection(g_in2Port[index], g_in2Pin[index], PIN_OUTPUT);
        GPIO_writePin(g_in1Port[index], g_in1Pin[index], LOGIC_LOW);
        GPIO_writePin(g_in2Port[index], g_in2Pin[index], LOGIC_LOW);
    }
}

void DcMotor_Rotate(DcMotor_ID motor_id, DcMotor_State state)
{
    uint8 in1 = LOGIC_LOW;
    uint8 in2 = LOGIC_LOW;

    if ((uint8)motor_id >= DCMOTOR_COUNT)
    {
        return;
    }

    if (state == DC_MOTOR_CW)
    {
        in1 = LOGIC_HIGH;
    }
    else if (state == DC_MOTOR_ACW)
    {
        in2 = LOGIC_HIGH;
    }
    else
    {
    }

    GPIO_writePin(g_in1Port[motor_id], g_in1Pin[motor_id], in1);
    GPIO_writePin(g_in2Port[motor_id], g_in2Pin[motor_id], in2);
}
