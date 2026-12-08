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

// UPDATE STATUS - Refreshes page automatically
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
    }
    catch
    {
        document.getElementById("connection").textContent =
            "Disconnected";
    }
}

setInterval(updateStatus, 250);

updateStatus();