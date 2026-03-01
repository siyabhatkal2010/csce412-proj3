#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @file Request.h
 * @author Siya Bhatkal
 * @date 2026
 * @brief Defines the Request data structure for the load balancer simulation.
 *
 * This file contains the Request struct, which represents a single web
 * request in the load balancer system. Each request contains input and
 * output IP addresses, processing time, and job type.
 */

/**
 * @struct Request
 * @brief Represents a single web request.
 *
 * Stores all information required for a web server to process
 * a request, including IP addresses, job duration, and job type.
 */
struct Request{
    
    /** IP address of the requester */
    std::string ip_in;

    /** IP address where the response should be sent */
    std::string ip_out;

    /** Number of clock cycles required to complete the request */
    int time;

    /**
     * Job type:
     * - 'P' = Processing job (CPU-heavy computation)
     * - 'S' = Streaming job (network bandwidth-heavy)
     */
    char job_type;
};

#endif