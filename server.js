require("./mqttClient");
// Import the Express library
const express = require("express");

// Create an Express application
const app = express();

// Define the port number
const PORT = 3000;

// Home page
app.get("/", (req, res) => {
    res.send("IoT Backend is running!");
});

// Start the server
app.listen(PORT, () => {
    console.log(`Server is running on http://localhost:${PORT}`);
});