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