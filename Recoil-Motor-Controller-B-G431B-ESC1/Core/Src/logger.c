#include <stddef.h>
#include "logger.h"

#define LOG_SIZE 800 //samples

static ControlSample control_log[LOG_SIZE];
static uint32_t log_index = 0;
static volatile bool logging_enabled = false;
static uint16_t sample_count = 0;

void Logger_setLoggingEnabled(bool enabled) {

    if (enabled && !logging_enabled) {
        log_index = 0;
        sample_count = 0;
    }

    logging_enabled = enabled;
}

//record in circular buffer
void Logger_record(ControlSample sample)
{
    if (logging_enabled)
    {
        control_log[log_index] = sample;

        if (log_index == LOG_SIZE - 1)
        {
            log_index = 0;
        }
        else
        {
            log_index++;
        }

        if (sample_count < LOG_SIZE)
        {
            sample_count++;
        }
    }
}

bool Logger_getLoggingEnabled(void){
	return logging_enabled;
}

uint16_t Logger_getSampleCount(void){
	return sample_count;
}

bool Logger_getSample(uint16_t index, ControlSample *sample)
{
    if (index >= sample_count || sample == NULL)
    {
        return false;
    }

    uint16_t buffer_index;

    if (sample_count == LOG_SIZE)
    {
        buffer_index = (log_index + index) % LOG_SIZE;
    }
    else
    {
        buffer_index = index;
    }

    *sample = control_log[buffer_index];

    return true;
}

