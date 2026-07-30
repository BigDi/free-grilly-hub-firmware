# MQTT & Home Assistant Auto Discovery

Free-Grilly Hub Firmware supports extensive communication via MQTT. It allows you to both send and receive data locally without relying on any cloud services, making it perfectly suited for Smart Home environments.

You can configure your MQTT broker settings directly in the web interface (under **Settings**). 

## Home Assistant Auto Discovery

One of the key features of this fork is **Home Assistant Auto Discovery**. If you use Home Assistant and have MQTT enabled, you no longer need to manually write YAML configurations for your probes or device settings!

1. In the Free-Grilly web interface, go to **Settings**.
2. Enter your MQTT Broker details.
3. Check the **Enable HA Discovery** box.
4. Save your settings.

Once connected, Free-Grilly will automatically publish discovery payloads to the `homeassistant/` topic (configurable in settings). Home Assistant will instantly recognize the Grilleye device and populate it with sensors for:
- Current temperatures (Probes 1 to 8)
- Target temperatures 
- Device status (Battery level, Wi-Fi signal, IP address)

## Raw MQTT Topics

If you are using a different Smart Home system (like openHAB or ioBroker) or want to integrate with the Free-Grilly Hub Dashboard manually, you can use the raw topics.

The data being sent and received is in JSON format (matching the REST API). The default base topic prefix is **`free-grilly`**.

The structure uses your device's unique identifier (UUID) generated on first boot.

### Publishing (Telemetry sent BY the grill)
- `<prefix>/<uuid>/grill` (Status like battery, uptime, etc. Sent periodically.)
- `<prefix>/<uuid>/probes` (Probe temperatures and names. Sent on changes or periodically.)
- `<prefix>/<uuid>/settings` (Device settings. Sent on changes.)

*Example: `free-grilly/43c62ed2-4dc0-41a5-8f71-16db60155739/grill`*

### Subscribing (Commands sent TO the grill)
- `<prefix>/<uuid>/config/probes`
- `<prefix>/<uuid>/config/settings`

When you publish a command to `/config/probes` or `/config/settings`, Free-Grilly will apply the changes and then publish a new message with a 0-byte payload to the same topic (clearing the retained message so it doesn't get processed again on reboot).

## Testing your MQTT connection

MQTT is basically "fire and forget." Free-Grilly will send data to the broker you provide, but if the broker isn't listening, you won't see an error.

To debug your MQTT flow:
1. Use an MQTT client like **MQTT Explorer** (available for Windows, Mac, Linux).
2. Connect it to your broker (e.g., your Home Assistant IP).
3. Subscribe to `#` (wildcard) or `free-grilly/#`.
4. You should see the device UUID appear and JSON payloads updating as temperatures change.

![MQTT Explorer or HA Dashboard](screenshots/mqtt_client_dashboard.png "MQTT Client Dashboard")
*(Replace this screenshot with your own MQTT Explorer or Home Assistant view!)*