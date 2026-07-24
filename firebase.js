const { initializeApp, cert } = require("firebase-admin/app");
const { getDatabase } = require("firebase-admin/database");

const serviceAccount = require("./serviceAccountKey.json");

initializeApp({
    credential: cert(serviceAccount),
    databaseURL:
        "https://esp32-iot-project-2de9d-default-rtdb.europe-west1.firebasedatabase.app"
});

const db = getDatabase();

module.exports = db;