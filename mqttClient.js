const mqtt = require("mqtt");
const fs = require("fs");
const db = require("./firebase");
const intervalRef = db.ref("settings/publishInterval");
const alarmsRef = db.ref("settings/alarms");
const modeRef = db.ref("settings/mode");


const csvFile = "sensor_data.csv";
let latestTemperature = null;
let latestHumidity = null;
let currentMode = "Unknown";


if (!fs.existsSync(csvFile)) {

 fs.writeFileSync(
    csvFile,
    "Date,Time,Temperature,Humidity,Mode\n"
);
}


const options = {
    host: "b587b02bcf1d4e0fbede90319336710f.s1.eu.hivemq.cloud",
    port: 8883,
    protocol: "mqtts",

    username: "esp32",
    password: "carlbedran",
};

// Connect to HiveMQ Cloud
const client = mqtt.connect(options);

// When connected successfully
client.on("connect", () => {

    console.log("Connected to HiveMQ Cloud!");

    client.subscribe("home/temperature", (err) => {
        if (!err)
            console.log("Subscribed to topic: home/temperature");
    });

    client.subscribe("home/humidity", (err) => {
        if (!err)
            console.log("Subscribed to topic: home/humidity");
    });

    client.subscribe("home/settings/mode", (err) => {
        if (!err)
            console.log("Subscribed to topic: home/settings/mode");
    });

    client.subscribe("home/settings/interval", (err) => {
        if (!err)
            console.log("Subscribed to topic: home/settings/interval");
    });

    client.subscribe("home/settings/alarms", (err) => {
        if (!err)
            console.log("Subscribed to topic: home/settings/alarms");
    });

});

// Listen for interval changes in Firebase
intervalRef.on("value", (snapshot) => {

    const interval = snapshot.val();

    console.log(`New publish interval: ${interval} seconds`);

    client.publish(
        "home/settings/interval",
        interval.toString()
    );

    console.log("Interval sent to ESP32");

});

// Listen for mode changes in Firebase
modeRef.on("value", (snapshot) => {

    const mode = snapshot.val();

    currentMode = (mode == 1) ? "Interval" : "Alarm";

    console.log(`New scheduler mode: ${currentMode}`);

    client.publish(
        "home/settings/mode",
        mode.toString()
    );

    console.log("Scheduler mode sent to ESP32");

});


// Listen for alarm changes in Firebase
alarmsRef.on("value", (snapshot) => {

    const alarms = snapshot.val();

    if (!alarms)
        return;



    const alarmList = Object.values(alarms).join(",");

    console.log("New alarm list:", alarmList);

    client.publish(
        "home/settings/alarms",
        alarmList
    );

    console.log("Alarm list sent to ESP32");

});


// When a message is received
client.on("message", (topic, message) => {

    const value = parseFloat(message.toString());

    console.log(`Message received on ${topic}: ${value}`);

if (topic === "home/temperature") {

    latestTemperature = value;

    db.ref("sensor/temperature").set(value);

}

if (topic === "home/humidity") {

    latestHumidity = value;

    db.ref("sensor/humidity").set(value);

}

if (topic === "home/settings/mode") {

    db.ref("settings/mode").set(parseInt(message));

    console.log("Mode updated in Firebase.");

}

if (topic === "home/settings/interval") {

    db.ref("settings/publishInterval").set(parseInt(message));

    console.log("Interval updated in Firebase.");

}

if (topic === "home/settings/alarms") {

    const alarmArray = message.toString().split(",");

    const alarmsObject = {};

    alarmArray.forEach((alarm, index) => {
        alarmsObject[index] = alarm;
    });

    db.ref("settings/alarms").set(alarmsObject);

    console.log("Alarm list updated in Firebase.");

}



if (latestTemperature !== null && latestHumidity !== null) {

    const now = new Date();

    const date = now.toLocaleDateString("en-CA");

    const time = now.toLocaleTimeString("en-GB");

const row =
    `${date},${time},${latestTemperature},${latestHumidity},${currentMode}\n`;

    fs.appendFileSync(csvFile, row);

    console.log("Sensor data saved to CSV.");

    latestTemperature = null;
    latestHumidity = null;

}


});

// If an error occurs
client.on("error", (err) => {
    console.error("Connection error:", err);
});