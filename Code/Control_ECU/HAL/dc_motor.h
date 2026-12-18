#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include "std_types.h"

#define DCMOTOR_COUNT 2U

typedef enum
{
    DCMOTOR_1,
    DCMOTOR_2
} DcMotor_ID;

typedef enum
{
    DC_MOTOR_STOP,
    DC_MOTOR_CW,
    DC_MOTOR_ACW
} DcMotor_State;

void DcMotor_Init(void);
void DcMotor_Rotate(DcMotor_ID motor_id, DcMotor_State state);

#endif
