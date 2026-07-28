#include <stdio.h>
#include <stdlib.h>

#include "Scheduler.h"
#include "Status.h"

int main(void) {
    const SchedulerConfig config = {
        15,
        40,
        4,
        2026U
    };

    STATUS status = runRoundRobinSimulation(&config);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "Simulation failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
