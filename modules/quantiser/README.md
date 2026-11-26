# "tune table of contents" - quantiser module

an arduino-based dual quantiser module

being arduino-based, there's not much to say about this one in terms of circuit design. it's basically all just in support of connecting the arduino to the mcp4728 breakout board, and in turn, connecting those to the inputs, outputs and rotary encoders that let it all speak to the outside world. still, i like to be able to point to where each part came from, so i will say that the schottky diodes flanking each input line are something i added based on a very helpful [stack overflow post](https://electronics.stackexchange.com/a/660820) and seem to do a good job of preventing any signals outside the expected 0-5v range from blowing up the arduino. oh, and the weird setup around the 78l05 allows it to be dialed in to exactly 5v, which is important for ensuring accuracy of the dac output. that part is just from the the [datasheet](https://www.ti.com/lit/ds/symlink/lm78l.pdf) (fig. 7-5).

on the software side, i started off by looking at the code for [tinyquan](https://github.com/alicedb2/tinyQuan), but the approach of denoting scales by notes rather than by control voltages (or like, by dac output levels i guess,) directly would've locked me out of including microtonal scales, so i ended up just writing everything from scratch. i think the inspiration is still obvious enough though. at the very least, i had no idea about arduino's "program memory" stuff before i read through that code, amongst other things. c++ is still pretty alien to me as a primarily functional programmer, so i learn a lot each time i mess with arduinos like this. whether i want to or not.

it's a little hard to judge modules that deal with control voltages, they kinda work or they don't, and this works, so i guess i'm happy with it? it's a little lacking in terms of how many scales it includes, but there's nothing stopping me adding more. the problem there is that i.... don't actually know very much music theory. so the included scales are like, the most common ones that even a novice like me knows, plus a bunch that caught my eye while looking through lists of scales and which seemed kind of interesting. i also included a couple of microtonal "scales": the [wendy carlos harmonic scale](https://en.xen.wiki/w/Carlos_harmonic_scale) and a chromatic scale in [wolf tuning](https://www.youtube.com/watch?v=uf2lwt-CqcU). i think technically the latter is probably not actually a separate scale in its own right, and did consider implementing it the "correct" way by adding support for different tunings, but given the mcp4728's output isn't particularly high resolution, i figured the differences for most tunings would be too subtle to notice and instead did this as a compromise. maybe some day i'll reconsider and add it anyway....

other notes:

- as mentioned, the dac's output is affected by its input voltage. use VR1 to bring it in as close to 5v as possible.
- if you wanna build this as a 4hp module like i did, you're gonna want to leave off (or desolder) the 2x3 pin header on top of the arduino so it doesn't stick out past the panel. learned that the hard way...

## schematics

### circuit diagram
<img
  src="./quantiser.svg"
  title="&quot;tune table of contents&quot; quantiser module circuit diagram"
/>

### stripboard layout
<img
  src="./quantiser.png"
  title="&quot;tune table of contents&quot; quantiser module stripboard layout"
/>

### bill of materials
<table cellspacing="0" border="1">
  <tr>
    <th>Name</th>
    <th>Value</th>
    <th>Quantity</th>
    <th>Notes</th>
  </tr>
  <tr>
    <td>MC</td>
    <td>arduino nano</td>
    <td>1</td>
    <td>or compatible clone lol</td>
  </tr>
  <tr>
    <td>OLED Display</td>
    <td>SSD1306 64x32 (i2c)</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>DAC</td>
    <td>MCP4728 breakout board</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>Vero Board</td>
    <td>22 columns x 23 rows</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>C1, C2</td>
    <td>10uF 50V electrolytic capacitors</td>
    <td>2</td>
    <td></td>
  </tr>
  <tr>
    <td>C3, C4, C5, C6, C7, C8, C9, C10, C11</td>
    <td>100nF 50V ceramic capacitors</td>
    <td>9</td>
    <td></td>
  </tr>
  <tr>
    <td>D1</td>
    <td>1N4007 rectifier diode</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>D2, D3, D4, D5</td>
    <td>BAT48 schottky diodes</td>
    <td>4</td>
    <td></td>
  </tr>
  <tr>
    <td>IC1</td>
    <td>TL072 dual op-amp</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>J1, J2</td>
    <td>3.5mm switched mono jack sockets</td>
    <td>2</td>
    <td></td>
  </tr>
  <tr>
    <td>J3, J4</td>
    <td>3.5mm mono jack sockets</td>
    <td>2</td>
    <td></td>
  </tr>
  <tr>
    <td>PH1</td>
    <td>10 pin IDC socket</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>PH2, PH3</td>
    <td>2.54mm pin sockets (15 x 1)</td>
    <td>2</td>
    <td></td>
  </tr>
  <tr>
    <td>PH4</td>
    <td>2.54mm pin socket (10 x 1)</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>PH5</td>
    <td>2.54mm pin socket (4 x 1)</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>Q1</td>
    <td>78L05 5V linear regulator</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>R1</td>
    <td>10Ω 0.25W resistor</td>
    <td>1</td>
    <td></td>
  </tr>
  <tr>
    <td>R2, R11, R12</td>
    <td>1K 0.25W resistors</td>
    <td>3</td>
    <td></td>
  </tr>
  <tr>
    <td>R3, R4, R5, R6, R7, R8, R9, R10</td>
    <td>10K 0.25W resistors</td>
    <td>8</td>
    <td></td>
  </tr>
  <tr>
    <td>SW1, SW2</td>
    <td>20 position switched rotary encoders</td>
    <td>2</td>
    <td></td>
  </tr>
  <tr>
    <td>VR1</td>
    <td>500Ω linear multi-turn trim pot</td>
    <td>1</td>
    <td></td>
  </tr>
</table>
