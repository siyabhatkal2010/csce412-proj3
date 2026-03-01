#include "Load_balancer.h"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
bool isBlockedIP(const std::string& ip) {
    return ip.rfind("192.168.", 0) == 0;
}
  // forward declaration
/**
 * @brief Generates a random request.
 *
 * Produces random IP addresses, job duration, and job type.
 * Blocked IP ranges are filtered by firewall rules.
 *
 * @return Generated Request object.
 */
Request createRandomRequest() {
    Request r;
    do {
        r.ip_in = std::to_string(rand()%256) + "." + std::to_string(rand()%256) + "." + std::to_string(rand()%256) + "." +
        std::to_string(rand()%256);
        if (isBlockedIP(r.ip_in)) {
            std::cout << RED << "[FIREWALL] Blocked IP: " << r.ip_in << RESET << std::endl;
        }
    } while (isBlockedIP(r.ip_in));

    r.ip_out = std::to_string(rand()%256) + "." +
               std::to_string(rand()%256) + "." +
               std::to_string(rand()%256) + "." +
               std::to_string(rand()%256);
    r.time = rand() % 50 + 1;
    r.job_type = (rand() % 2 == 0) ? 'P' : 'S';
    return r;
}
/**
 * @brief Constructs the load balancer.
 *
 * Loads configuration parameters and initializes web servers.
 *
 * @param initial_servers Number of servers to create.
 * @param cooldown Cooldown between scaling actions.
 */

Load_balancer::Load_balancer(int initial_servers, int cooldown){
    loadConfig();
    clock = 0;
    //default is 50 ticks
    this->cooldown = cooldown;
    cooldown_counter = 0;
    for (int i = 0; i < initial_servers; i++){
        servers.push_back(new Web_server());
    }
}

/**
 * @brief Destructor.
 *
 * Frees dynamically allocated web servers.
 */
Load_balancer::~Load_balancer(){
    for (auto a : servers){
        delete a;
    }
}

/**
 * @brief Generates the initial full request queue.
 */
void Load_balancer::generateInitialQueue(){
    //initial queue size is 100 * number of servers
    int initial_size = servers.size() * 100;

    for(int i = 0; i < initial_size; i++){
        //generate requests
        q.push(createRandomRequest());
    }
}
/**
 * @brief Assigns queued jobs to idle servers.
 */
void Load_balancer::distributeRequests(){
    for(auto server : servers){
        //if server is not busy and queue is not empty then pop the queue
        if(!server->is_busy() && !q.empty()){
            server->job(q.pop());
        }
    }
}
/**
 * @brief Advances all servers by one clock cycle.
 */
void Load_balancer::updateServers(){
    for(auto server: servers){
        server->clock_cycle();
    }
}
/**
 * @brief Dynamically balances server count.
 *
 * Adds or removes servers based on queue thresholds.
 */
void Load_balancer::balanceLoad() {
    if (cooldown_counter > 0) {
        cooldown_counter--;
        return;
    }
    //get the queue size
    int qsize = q.size();
    //get the server size
    int s = servers.size();
    
    if (qsize > max_thresh * s) {
        addServer();
        cooldown_counter = cooldown;
        std::cout << GREEN << "[LOAD BALANCER] Added a server. Total servers: "
                  << servers.size() << RESET << std::endl;

    }
    else if (qsize < min_thresh * s && s > 1) {
        removeServer();
        cooldown_counter = cooldown;
        std::cout << YELLOW << "[LOAD BALANCER] Removed a server. Total servers: "
                  << servers.size() << RESET << std::endl;
    }
}
/**
 * @brief Adds a new server.
 */
void Load_balancer::addServer() {
    servers.push_back(new Web_server());
}
/**
 * @brief Removes a server.
 */


void Load_balancer::removeServer() {
    delete servers.back();
    servers.pop_back();
}
/**
 * @brief Generates random new incoming requests.
 */
void Load_balancer::run(int total_cycles) {
    std::ofstream logFile("simulation.log");
    generateInitialQueue();

    int startingQueueSize = q.size();
    int totalRequests = startingQueueSize;
    int blockedRequests = 0;
    int serversAdded = 0;
    int serversRemoved = 0;

    int minTaskTime = 50, maxTaskTime = 1; // for task time range

    // update min/max task time from initial queue
    std::queue<Request> tempQueue = q.getQueueCopy(); // You may need to add this helper in Request_Queue
    while (!tempQueue.empty()) {
        int t = tempQueue.front().time;
        if (t < minTaskTime) minTaskTime = t;
        if (t > maxTaskTime) maxTaskTime = t;
        tempQueue.pop();
    }

    for (clock = 1; clock <= total_cycles; clock++) {
        // generate dynamic requests
        if (rand() % 100 < arrival_rate) {
            Request r = createRandomRequest();
            if (isBlockedIP(r.ip_in)) blockedRequests++;
            else {
                q.push(r);
                totalRequests++;
                if (r.time < minTaskTime) minTaskTime = r.time;
                if (r.time > maxTaskTime) maxTaskTime = r.time;
            }
        }

        distributeRequests();
        updateServers();

        // before balance load, store server count
        int prevServers = servers.size();
        balanceLoad();
        if (servers.size() > prevServers) serversAdded++;
        else if (servers.size() < prevServers) serversRemoved++;

        if (clock % 1000 == 0) {
            std::cout << "Time: " << clock
                      << " | Servers: " << servers.size()
                      << " | Queue: " << q.size() << "\n";
            logFile << "Time: " << clock
                    << " | Servers: " << servers.size()
                    << " | Queue: " << q.size() << std::endl;
        }
    }

    int endingQueueSize = q.size();

    // Summary
    logFile << "\n--- Simulation Summary ---\n";
    logFile << "Total simulation cycles: " << total_cycles << std::endl;
    logFile << "Starting queue size: " << startingQueueSize << std::endl;
    logFile << "Ending queue size: " << endingQueueSize << std::endl;
    logFile << "Task time range: " << minTaskTime << " - " << maxTaskTime << std::endl;
    logFile << "Total requests processed/generated: " << totalRequests << std::endl;
    logFile << "Servers added: " << serversAdded << std::endl;
    logFile << "Servers removed: " << serversRemoved << std::endl;
    logFile << "Blocked requests (firewall): " << blockedRequests << std::endl;

    std::cout << "Simulation complete. Summary written to simulation.log" << std::endl;
    logFile.close();
}
/**
 * @brief Checks whether an IP address is blocked.
 *
 * Blocks internal or suspicious IP ranges.
 *
 * @param ip IP address string.
 * @return true if blocked.
 */

/**
 * @brief Loads configuration parameters from config.txt.
 */
void Load_balancer::loadConfig() {
    std::ifstream file("config.txt");
    std::string key;
    while (file >> key) {
        if (key.find("arrival_rate") != std::string::npos)
            file >> arrival_rate;
        else if (key.find("cooldown") != std::string::npos)
            file >> cooldown;
        else if (key.find("min_threshold") != std::string::npos)
            file >> min_thresh;
        else if (key.find("max_threshold") != std::string::npos)
            file >> max_thresh;
    }
}