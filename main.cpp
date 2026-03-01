#include "Load_balancer.h"
#include <iostream>

int main() {
    int numServers = 10;       // example: 10 servers
    int totalCycles = 10000;   // run simulation for 10000 cycles

    Load_balancer lb(numServers);
    lb.run(totalCycles);

    return 0;
}