#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Status.h"

typedef struct schedulerConfigType {
    int duration;
    int arrivalProbabilityPercent;
    int maxCpuTime;
    unsigned int randomSeed;
} SchedulerConfig;

extern STATUS runRoundRobinSimulation(const SchedulerConfig* config);

#endif
