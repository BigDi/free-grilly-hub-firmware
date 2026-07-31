
#include <functional>

#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFi.h>

#include "Config.h"
#include "Grill.h"
#include "JsonUtilities.h"
#include "Mqtt.h"
#include "Display.h"

// Set this to config::json_buffer_size, cant do this dynamically
char mqtt_json_buffer[3000];

void Mqtt::setup(String mqtt_broker, int mqtt_port){

    Mqtt::client_name            = "free-grilly-" + config::grill_uuid;
    String topic_prefix          = config::mqtt_topic + "/" + config::grill_uuid;

    Mqtt::pub_topic_grill        = topic_prefix + "/grill" ;

    Mqtt::sub_topic_settings     = topic_prefix + "/config/settings";
    Mqtt::sub_topic_probes       = topic_prefix + "/config/probes";
    Mqtt::sub_topic_display      = topic_prefix + "/config/display";

    Mqtt::setServer(mqtt_broker.c_str(), mqtt_port);
    Mqtt::setBufferSize(config::mqtt_buffer_size);

    // Needed because otherwise we'd have to use static members
    // https://blog.mbedded.ninja/programming/languages/c-plus-plus/callbacks/#stdfunction-with-stdbind
    Mqtt::setCallback(std::bind(&Mqtt::receive_callback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
}

void Mqtt::publish_grill(){
    config::json_handler.load_json_status(mqtt_json_buffer);
    Mqtt::publish(Mqtt::pub_topic_grill.c_str(), mqtt_json_buffer);
}


void Mqtt::receive_callback(char* topic, byte* payload, unsigned int length){

    Serial.printf("MQTT Message arrived on [%s] ", topic);

    for (unsigned int i = 0; i < length; i++){
        // For debugging
        // Serial.print((char)payload[i]);
        mqtt_json_buffer[i] = (char)payload[i];
    }
    Serial.println();

    if (String(topic) == Mqtt::sub_topic_probes){
        jsonResult result = config::json_handler.save_json_probes(mqtt_json_buffer);

        //Wipe the retained message, unsub and sub again to not trigger an echo loop
        Mqtt::unsubscribe(Mqtt::sub_topic_probes.c_str());
        Mqtt::publish(Mqtt::sub_topic_probes.c_str(), nullptr, 0, true);
        Mqtt::subscribe(Mqtt::sub_topic_probes.c_str());
    }

    if (String(topic) == Mqtt::sub_topic_settings){
        jsonResult result = config::json_handler.save_json_settings(mqtt_json_buffer);

        //Wipe the retained message, unsub and sub again to not trigger an echo loop
        Mqtt::unsubscribe(Mqtt::sub_topic_settings.c_str());
        Mqtt::publish(Mqtt::sub_topic_settings.c_str(), nullptr, 0, true);
        Mqtt::subscribe(Mqtt::sub_topic_settings.c_str());
    }

    if (String(topic) == Mqtt::sub_topic_display){
        String payload_str = String(mqtt_json_buffer);
        payload_str.toLowerCase();
        
        if (payload_str.indexOf("on") >= 0 && !display.is_screen_on) display.toggle_screen();
        else if (payload_str.indexOf("off") >= 0 && display.is_screen_on) display.toggle_screen();
        else if (payload_str.indexOf("toggle") >= 0) display.toggle_screen();
        
        Mqtt::publish(Mqtt::sub_topic_display.c_str(), nullptr, 0, true);
    }
}

bool Mqtt::reconnect(){
    while (!Mqtt::connected()) {
        Serial.println("Trying to reconnect to MQTT server");

        if(!grill::wifi_connected){
            delay(5000);
            continue;
        }

        Mqtt::setServer(config::mqtt_broker.c_str(), config::mqtt_port);

        if(config::mqtt_user != "" && config::mqtt_password != ""){
            Serial.println("Trying to connect to MQTT using user/pass");
            if(!Mqtt::connect(Mqtt::client_name.c_str(), config::mqtt_user.c_str(), config::mqtt_password.c_str())){
                Serial.print("MQTT Connection failed, rc= ");
                Serial.print(Mqtt::state());
                Serial.println("Waiting 5 seconds to retry");
                delay(5000);
                continue;
            }
        } else {
            Serial.println("Trying to connect to MQTT without authentication");
            if(!Mqtt::connect(Mqtt::client_name.c_str())){
                Serial.print("MQTT Connection failed, rc= ");
                Serial.print(Mqtt::state());
                Serial.println("Waiting 5 seconds to retry");
                delay(5000);
                continue;
            }
        }
    }

    if(Mqtt::connected()){
        String topic_prefix = config::mqtt_topic + "/" + config::grill_uuid;

        Serial.print("MQTT Connected to server with client ");
        Serial.println(Mqtt::client_name);
        Serial.print("MQTT topic prefix ");
        Serial.println(topic_prefix);

        Mqtt::subscribe(Mqtt::sub_topic_settings.c_str());
        Mqtt::subscribe(Mqtt::sub_topic_probes.c_str());
        Mqtt::subscribe(Mqtt::sub_topic_display.c_str());

        Mqtt::publish_ha_discovery();

        Mqtt::publish_grill();
    }

    return true;
}

void Mqtt::publish_ha_discovery(){
    if(!config::mqtt_ha_discovery) return;

    String base_topic = config::mqtt_ha_discovery_prefix + "/sensor/free_grilly_" + config::grill_uuid;
    String device_name = config::grill_name.length() > 0 ? config::grill_name : "Free-Grilly";

    // Probes
    for(int i = 1; i <= 8; i++){
        JsonDocument doc;
        doc["name"] = "Probe " + String(i);
        doc["unique_id"] = "free_grilly_" + config::grill_uuid + "_probe" + String(i);
        doc["state_topic"] = Mqtt::pub_topic_grill;
        doc["value_template"] = "{{ value_json.probes[" + String(i - 1) + "].temperature }}";
        doc["unit_of_measurement"] = (config::temperature_unit == "celcius") ? "°C" : "°F";
        doc["device_class"] = "temperature";
        doc["state_class"] = "measurement";
        
        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"] = config::grill_uuid;
        device["name"] = device_name;
        device["manufacturer"] = "Free-Grilly";
        device["model"] = "Free-Grilly";
        device["sw_version"] = config::grill_firmware_version;

        String topic = base_topic + "_probe" + String(i) + "/config";
        serializeJson(doc, mqtt_json_buffer, config::json_buffer_size);
        Mqtt::publish(topic.c_str(), mqtt_json_buffer, true);
    }

    // Battery
    {
        JsonDocument doc;
        doc["name"] = "Battery";
        doc["unique_id"] = "free_grilly_" + config::grill_uuid + "_battery";
        doc["state_topic"] = Mqtt::pub_topic_grill;
        doc["value_template"] = "{{ value_json.battery_percentage }}";
        doc["unit_of_measurement"] = "%";
        doc["device_class"] = "battery";
        doc["state_class"] = "measurement";
        doc["entity_category"] = "diagnostic";
        
        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"] = config::grill_uuid;
        device["name"] = device_name;
        device["manufacturer"] = "Free-Grilly";
        device["model"] = "Free-Grilly";
        device["sw_version"] = config::grill_firmware_version;

        String topic = base_topic + "_battery/config";
        serializeJson(doc, mqtt_json_buffer, config::json_buffer_size);
        Mqtt::publish(topic.c_str(), mqtt_json_buffer, true);
    }
    
    // WiFi Signal
    {
        JsonDocument doc;
        doc["name"] = "WiFi Signal";
        doc["unique_id"] = "free_grilly_" + config::grill_uuid + "_wifi_signal";
        doc["state_topic"] = Mqtt::pub_topic_grill;
        doc["value_template"] = "{{ value_json.wifi_signal }}";
        doc["unit_of_measurement"] = "dBm";
        doc["device_class"] = "signal_strength";
        doc["state_class"] = "measurement";
        doc["entity_category"] = "diagnostic";
        
        JsonObject device = doc["device"].to<JsonObject>();
        device["identifiers"] = config::grill_uuid;
        device["name"] = device_name;
        device["manufacturer"] = "Free-Grilly";
        device["model"] = "Free-Grilly";
        device["sw_version"] = config::grill_firmware_version;

        String topic = base_topic + "_wifi_signal/config";
        serializeJson(doc, mqtt_json_buffer, config::json_buffer_size);
        Mqtt::publish(topic.c_str(), mqtt_json_buffer, true);
    }
}
