#ifndef LOAD_BALANCER_H
#define LOAD_BALANCER_H

#include "Web_server.h"
#include "Request_Queue.h"
#include <vector>
#include <string>

#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define RESET  "\033[0m"

/**
 * @file Load_balancer.h
 * @author Siya Bhatkal
 * @date 2026
 * @brief Load balancer class for distributing requests across servers.
 *
 * Simulates dynamic server scaling and load distribution using
 * real-world load balancing strategies.
 */

class Load_balancer {
private:
    /** List of active web servers */
    std::vector<Web_server*> servers;

    /** Queue storing incoming requests */
    Request_Queue q;

    /** Simulation clock */
    int clock;

    /** Probability of new request arrival */
    int arrival_rate = 30;

    /** Lower threshold for scaling */
    int min_thresh = 50;

    /** Upper threshold for scaling */
    int max_thresh = 80;

    /** Cooldown period between scaling decisions */
    int cooldown;

    /** Remaining cooldown time */
    int cooldown_counter;

    /** Adds a new web server */
    void addServer();

    /** Removes a web server */
    void removeServer();

    /** Generates random incoming requests */
    void generateRandomRequests();

    /** Distributes queued requests to idle servers */
    void distributeRequests();

    /** Advances all servers by one clock cycle */
    void updateServers();

    /** Balances server count based on queue size */
    void balanceLoad();



    /** Loads parameters from config file */
    void loadConfig();

public:
    /**
     * @brief Constructs a Load_balancer object.
     *
     * @param initial_servers Number of servers to start with.
     * @param cooldown Cooldown duration before re-scaling.
     */
    Load_balancer(int initial_servers, int cooldown = 50);

    /** Destructor: Deallocates all servers */
    ~Load_balancer();

    /** Generates initial request queue */
    void generateInitialQueue();

    /**
     * @brief Runs the simulation.
     *
     * @param total_cycles Number of clock cycles.
     */
    void run(int total_cycles);
};

#endif