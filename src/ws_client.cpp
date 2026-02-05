#include "tron_control/ws_client.hpp"

#include <string>
#include <functional>

WSClient::WSClient(const std::string& uri, const std::string& accid) 
    : server_uri_(uri), accid_(accid) {
    
    ws_client_.init_asio();
    ws_client_.set_message_handler(std::bind(&WSClient::on_message_, this, std::placeholders::_1, std::placeholders::_2));
}

void WSClient::run(){
    try {
        websocketpp::lib::error_code ec;
        ws_client_.connect(conn_);
        conn_ = ws_client_.get_connection(server_uri_, ec);
        conn_hdl_ = conn_->get_handle();
    } catch ( const websocketpp::exception & e) {
        std::cout << "WebSocket Exception: " << e.what() << std::endl;
    }
    ws_client_.run();
}


void WSClient::on_message_(websocketpp::connection_hdl hdl, client::message_ptr msg){
    std::cout << "Received message: " << msg->get_payload() << std::endl;
}

void WSClient::send_request(const std::string& title, const json& data){
    json message;
    message["accid"] = accid_;
    message["title"] = title;
    message["timestamp"] = std::chrono::duration_cast<std::chrono::milliseconds>(
                                std::chrono::system_clock::now().time_since_epoch()).count();
    message["guid"] = generate_guid();
    message["data"] = data;

    std::string message_str = message.dump();
    ws_client_.send(conn_hdl_, message_str, websocketpp::frame::opcode::text);
}

/**
 * @brief Generates a unique UUIDv4 identifier
 * @param none
 * @return String representation of UUID
 */
std::string WSClient::generate_guid() {
    boost::uuids::random_generator gen;
    boost::uuids::uuid u = gen();
    return boost::uuids::to_string(u);
}