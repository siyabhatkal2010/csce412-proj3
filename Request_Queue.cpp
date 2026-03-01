#include "Request_Queue.h"

/**
 * @file Request_Queue.cpp
 * @author Siya Bhatkal
 * @date 2026
 * @brief Implementation of the Request_Queue class.
 *
 * This file implements all the member functions of the
 * Request_Queue class, which manages a FIFO queue of
 * web requests for the load balancer simulation.
 */

/**
 * @brief Adds a request to the back of the queue.
 *
 * Inserts the given request into the request queue.
 *
 * @param r Request object to be inserted.
 */
void Request_Queue::push(const Request& r){
    request_queue.push(r);
}

/**
 * @brief Removes and returns the front request.
 *
 * Pops the first request from the queue and returns it.
 *
 * @return Request The request removed from the front of the queue.
 */
Request Request_Queue::pop(){
    Request r = request_queue.front();
    request_queue.pop();
    return r;
}

/**
 * @brief Checks if the queue is empty.
 *
 * @return true if the queue contains no elements, false otherwise.
 */
bool Request_Queue::empty() const{
    return request_queue.empty();
}

/**
 * @brief Returns the number of requests currently in the queue.
 *
 * @return int Current queue size.
 */
int Request_Queue::size() const{
    return request_queue.size();
}

std::queue<Request>Request_Queue::getQueueCopy() const {
    return request_queue;
}