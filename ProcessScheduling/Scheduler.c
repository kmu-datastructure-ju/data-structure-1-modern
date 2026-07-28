#include "Scheduler.h"

#include "LinkedQueue.h"

#include <stdio.h>
#include <stdlib.h>

static int isValidConfig(const SchedulerConfig* config) {
    return config->duration > 0 &&
        config->arrivalProbabilityPercent >= 0 &&
        config->arrivalProbabilityPercent <= 100 &&
        config->maxCpuTime > 0;
}

static void printJobEvent(const char* event, const Job* job) {
    printf(
        "%s: [P%d, arrival=%d, cpu=%d, remain=%d]\n",
        event,
        job->processID,
        job->arrivalTime,
        job->cpuTime,
        job->remainTime
    );
}

STATUS runRoundRobinSimulation(const SchedulerConfig* config) {
    LinkedQueue* queue;
    int nextProcessID = 0;
    int completedJobs = 0;
    long long totalTurnaroundTime = 0;
    STATUS status = STATUS_SUCCESS;

    if (config == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!isValidConfig(config)) {
        return STATUS_INVALID_ARGUMENT;
    }

    queue = createLinkedQueue();
    if (queue == NULL) {
        return STATUS_MEMORY_ALLOCATION;
    }

    srand(config->randomSeed);

    for (int currentTime = 0; currentTime < config->duration; currentTime++) {
        printf("\nCurrent time: %d\n", currentTime);

        if (rand() % 100 < config->arrivalProbabilityPercent) {
            Job newJob;

            newJob.processID = nextProcessID++;
            newJob.arrivalTime = currentTime;
            newJob.cpuTime = rand() % config->maxCpuTime + 1;
            newJob.remainTime = newJob.cpuTime;

            status = enqueueLinkedQueue(queue, newJob);
            if (status != STATUS_SUCCESS) {
                goto cleanup;
            }
            printJobEvent("Created", &newJob);
        }

        if (!emptyLinkedQueue(queue)) {
            Job runningJob;

            status = dequeueLinkedQueue(queue, &runningJob);
            if (status != STATUS_SUCCESS) {
                goto cleanup;
            }

            runningJob.remainTime--;
            printJobEvent("Executed", &runningJob);

            if (runningJob.remainTime > 0) {
                status = enqueueLinkedQueue(queue, runningJob);
                if (status != STATUS_SUCCESS) {
                    goto cleanup;
                }
            }
            else {
                int turnaroundTime = currentTime - runningJob.arrivalTime + 1;
                completedJobs++;
                totalTurnaroundTime += turnaroundTime;
                printJobEvent("Completed", &runningJob);
            }
        }

        status = printLinkedQueue(queue);
        if (status != STATUS_SUCCESS) {
            goto cleanup;
        }
    }

    printf("\nSimulation finished.\n");
    printf("Created jobs: %d\n", nextProcessID);
    printf("Completed jobs: %d\n", completedJobs);
    printf("Remaining jobs: %d\n", sizeLinkedQueue(queue));

    if (completedJobs > 0) {
        printf(
            "Average turnaround time: %.2f\n",
            (double)totalTurnaroundTime / completedJobs
        );
    }

cleanup:
    {
        STATUS destroyStatus = destroyLinkedQueue(queue);
        if (status == STATUS_SUCCESS) {
            status = destroyStatus;
        }
    }

    return status;
}
