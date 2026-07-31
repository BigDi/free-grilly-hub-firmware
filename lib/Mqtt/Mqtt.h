#pragma once
#include <Arduino.h>
#include <PubSubClient.h>

class Mqtt : public PubSubClient{

private:
    String client_name              = "";

    // topics to publish to
    String pub_topic_grill          = "";
    
    // topics to subscribe to
    String sub_topic_settings       = "";
    String sub_topic_probes         = "";
    String sub_topic_display        = "";

public:
    
    // Overload the class so that we can use our own callback with class methods
    Mqtt(Client& wifiClient) : PubSubClient(wifiClient) {};
    
    void setup(String mqtt_broker, int mqtt_port = 1883);
    
    void publish_grill();
    void publish_ha_discovery();
    
    bool reconnect();

protected:
    void receive_callback(char* topic, byte* payload, unsigned int length);

};