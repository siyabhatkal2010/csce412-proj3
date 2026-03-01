#include "Web_server.h"

/**
 * @brief Constructs a Web_server object.
 *
 * Initializes the server to an idle state with no assigned request.
 */
Web_server::Web_server(){
    busy = false;
    request_time = 0;   
}

/**
 * @brief Checks whether the server is busy.
 *
 * @return true if the server is currently processing a request.
 */
bool Web_server::is_busy() const{
    return busy;
}

/**
 * @brief Assigns a request to the server.
 *
 * The server becomes busy and the processing timer is set.
 *
 * @param r Request assigned to the server.
 */
void Web_server::job(const Request& r){
    current_job = r;
    request_time = r.time;
    busy = true;
}

/**
 * @brief Simulates one clock cycle of execution.
 *
 * Decrements the remaining processing time.
 * When time reaches zero, the server becomes idle.
 */
void Web_server::clock_cycle(){
    if(is_busy()){
        request_time--;
    }

    if(request_time <= 0){
        busy = false;
    }
}