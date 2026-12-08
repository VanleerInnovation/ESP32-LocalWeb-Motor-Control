let speed = 180;

const slider = document.getElementById("speedSlider");
const value = document.getElementById("speedValue");

slider.oninput = function ()
{
    speed = this.value;
    value.innerHTML = speed;

    fetch("/speed?value=" + speed);
};

document.getElementById("forward").onclick = function ()
{
    fetch("/forward");
};

document.getElementById("reverse").onclick = function ()
{
    fetch("/reverse");
};

document.getElementById("stop").onclick = function ()
{
    fetch("/stop");
};

// UPDATE STATUS - Refreshed mage automatically
async function updateStatus()
{
    try
    {
        const response = await fetch("/status");
        const data = await response.json();

        document.getElementById("connection").textContent = "Connected";

        document.getElementById("direction").textContent =
            data.direction;

        document.getElementById("currentSpeed").textContent =
            data.currentSpeed;

        document.getElementById("targetSpeed").textContent =
            data.targetSpeed;

        document.getElementById("state").textContent =
            data.state;

        document.getElementById("heap").textContent =
            Math.round(data.heap / 1024) + " KB";

        document.getElementById("rssi").textContent =
            data.rssi + " dBm";

        document.getElementById("ip").textContent =
            data.ip;

        document.getElementById("uptime").textContent =
            formatTime(data.uptime);
    }
    catch (err)
    {
        document.getElementById("connection").textContent = "Disconnected";
    }
}

function formatTime(ms)
{
    const totalSeconds = Math.floor(ms / 1000);

    const hours = Math.floor(totalSeconds / 3600);
    const minutes = Math.floor((totalSeconds % 3600) / 60);
    const seconds = totalSeconds % 60;

    return (
        String(hours).padStart(2, "0") + ":" +
        String(minutes).padStart(2, "0") + ":" +
        String(seconds).padStart(2, "0")
    );
}

setInterval(updateStatus, 250);

updateStatus();