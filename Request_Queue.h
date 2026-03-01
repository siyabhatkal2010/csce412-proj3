#ifndef REQUEST_QUEUE_H
#define REQUEST_QUEUE_H

#include <queue>
#include "Request.h"

/**
 * @file Request_Queue.h
 * @author Siya Bhatkal
 * @date 2026
 * @brief Defines the Request_Queue class for managing incoming requests.
 *
 * This file contains the declaration of the Request_Queue class, which
 * implements a FIFO queue for handling web requests in the load
 * balancer simulation.
 */

/**
 * @class Request_Queue
 * @brief Manages a queue of web requests.
 *
 * Implements a first-in, first-out (FIFO) request queue that stores
 * incoming requests before they are dispatched to available web servers.
 */
class Request_Queue {
private:
    
    /** Queue storing pending requests */
    std::queue<Request> request_queue;

public:

    /**
     * @brief Adds a request to the queue.
     * @param r Request to be added.
     */
    void push(const Request& r);

    /**
     * @brief Removes and returns the front request.
     * @return The next Request in the queue.
     */
    Request pop();

    /**
     * @brief Checks whether the queue is empty.
     * @return True if the queue is empty, false otherwise.
     */
    bool empty() const;

    /**
     * @brief Returns the number of requests in the queue.
     * @return Current queue size.
     */
    int size() const;

    std::queue<Request> getQueueCopy() const;
};

#endif