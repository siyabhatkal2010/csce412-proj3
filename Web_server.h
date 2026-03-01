#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include "Request.h"

/**
 * @file Web_server.h
 * @author Siya Bhatkal
 * @date 2026
 * @brief Declaration of the Web_server class.
 *
 * This class simulates a web server in a load balancer environment.
 * Each server processes one request at a time and tracks its
 * execution using clock cycles.
 */

class Web_server {
private:
    /** Indicates whether the server is currently processing a request */
    bool busy;

    /** Remaining time required to finish the current request */
    int request_time;

    /** The request currently being processed */
    Request current_job;

public:
    /**
     * @brief Constructs a Web_server object.
     *
     * Initializes the server as idle with no assigned job.
     */
    Web_server();

    /**
     * @brief Checks whether the server is busy.
     *
     * @return true if the server is processing a request, false otherwise.
     */
    bool is_busy() const;

    /**
     * @brief Assigns a new request to the server.
     *
     * Sets the server to busy and initializes the processing time.
     *
     * @param r Request to be processed.
     */
    void job(const Request& r);

    /**
     * @brief Simulates a single clock cycle of processing.
     *
     * Decrements the remaining time for the current job.
     * When processing is complete, the server becomes idle.
     */
    void clock_cycle();
};

#endif