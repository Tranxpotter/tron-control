#ifndef TRON_CONTROL_WS_CLIENT_HPP
#define TRON_CONTROL_WS_CLIENT_HPP

#include <websocketpp/client.hpp>
#include <websocketpp/config/asio_no_tls_client.hpp>
#include <iostream>
#include <nlohmann/json.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <string>

using json = nlohmann::json;

typedef websocketpp::client<websocketpp::config::asio_client> client;
/*How to generate docstring in c++?*/
class WSClient{
    public: 
        WSClient(const std::string& uri, const std::string& accid);
        void run();
        void send_request(const std::string& title, const json& data);

    
    private: 
        std::string server_uri_; // Websocket server uri
        std::string accid_; // Unique identifier for the robot

        client ws_client_;
        client::connection_ptr conn_;
        websocketpp::connection_hdl conn_hdl_;
        std::string generate_guid();

        void on_message_(websocketpp::connection_hdl hdl, client::message_ptr msg);
        
};

#endif