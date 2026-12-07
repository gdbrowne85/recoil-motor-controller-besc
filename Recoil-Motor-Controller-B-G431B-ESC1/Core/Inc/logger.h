/*
 * logger.h
 *
 *  Created on: Nov 26, 2026
 *      Author: Glen Browne
*/

#ifndef INC_LOGGER_H
#define INC_LOGGER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    float position_target;
    float position_setpoint;
    float position_measured;
    float velocity_measured;
    float torque_command;
} ControlSample;

typedef enum {
    LOGDATA_POSITION_TARGET   = 0x01,
    LOGDATA_POSITION_SETPOINT = 0x02,
    LOGDATA_POSITION_MEASURED = 0x03,
    LOGDATA_VELOCITY_MEASURED = 0x04,
    LOGDATA_TORQUE_COMMAND    = 0x05,
} logDataType;

void Logger_record(ControlSample sample);

void Logger_setLoggingEnabled(bool enabled);

bool Logger_getLoggingEnabled(void);

uint16_t Logger_getSampleCount(void);

bool Logger_getSample(uint16_t index, ControlSample *sample);

#endif
