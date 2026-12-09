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

                // Connection
        document.getElementById("connection").textContent = "🟢 Connected";
    
        // Running
        document.getElementById("running").textContent =
            data.running ? "🟢 Yes" : "⚪ No";

        // State
        const stateElement = document.getElementById("state");
        stateElement.textContent = data.state;

        switch (data.state)
        {
            case "Running":
                stateElement.style.color = "#2ecc71";
                break;

            case "Accelerating":
                stateElement.style.color = "#f1c40f";
                break;

            case "Decelerating":
                stateElement.style.color = "#e67e22";
                break;

            case "ChangingDirection":
                stateElement.style.color = "#3498db";
                break;

            case "Stopped":
                stateElement.style.color = "#95a5a6";
                break;

            case "Fault":
                stateElement.style.color = "#e74c3c";
                break;

            default:
                stateElement.style.color = "white";
                break;
        }

        
        const forwardButton = document.getElementById("forward");
        const reverseButton = document.getElementById("reverse");

        forwardButton.classList.remove("active");
        reverseButton.classList.remove("active");

        if (data.direction === "Forward")
        {
            forwardButton.classList.add("active");
        }
        else
        {
            reverseButton.classList.add("active");
        }

        const speedBar = document.getElementById("speedBar");

        speedBar.style.width =
            (data.currentSpeed / 255 * 100) + "%";


        document.getElementById("direction").textContent =
            data.direction;

        document.getElementById("currentSpeed").textContent =
            data.currentSpeed;

        document.getElementById("targetSpeed").textContent =
            data.targetSpeed;

        document.getElementById("firmware").textContent =
            data.firmware;

        document.getElementById("build").textContent =
            data.build;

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
        document.getElementById("connection").textContent = "🔴 Disconnected";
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

function formatUptime(ms)
{
    const seconds = Math.floor(ms / 1000);

    const hrs = Math.floor(seconds / 3600);
    const mins = Math.floor((seconds % 3600) / 60);
    const secs = seconds % 60;

    return `${hrs}:${String(mins).padStart(2,'0')}:${String(secs).padStart(2,'0')}`;
}

setInterval(updateStatus, 250);

updateStatus();