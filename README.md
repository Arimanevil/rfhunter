# RFHunter V4.02 — maintenance revision

This project is an RF Signal Scanner built using an ESP32, AD8317 RF detector, and various other components. It's designed to detect and measure RF signals in the environment and display the signal strength on an OLED display. It reports relative RF activity; it cannot identify the source, establish the presence or absence of a camera, or measure calibrated RF power.

<center><img src="v4.gif" alt="RFHunter V4.0" width="50%">
</center>

See the video here: https://x.com/rogerscissp/status/1847721651359850985

## Updates

2024-10-30 First Tag from the Wild! [RFHunter on X](https://x.com/LukeSwitzer_/status/1851430655499919486)

<center><img src="tagged.jpg" width="50%"></center>


2024-10-28 RFHunter hit #1 on hackernews this week!
<center><img src="hackernews1.png" alt="Hacker News" width="50%"></center>

I've have a number of interesting products in the works.  I'll share more details soon.

> **Note:** I've had some interesting comments under the issues section of this repo.  If you're making one of these you may want to look. It was suggest you could modif this board to not need a boost converter.  I've not tried this yet but I may give it a shot.  If you do please let me know how it goes.

## Ready for Primetime


V4 here snaps together with zero tools, has space in the bottom for a battery, and a charge controller, and in place of the 9V battery you have a boost converter.  Now you only need 1 battery, and it should last weeks or months depending on usage cycles.

<center><img src="parts.jpg" alt="Parts" width="50%"></center>


## Author

Matthew Rogers a simple hacker from the United States.
- Website: [matthewrogers.org](https://matthewrogers.org)
- Twitter: [@rogerscissp](https://x.com/rogerscissp)
- LinkedIn: [Matthew Rogers](https://www.linkedin.com/in/matthewrogerscissp/)

## License

This project is licensed under the GNU General Public License v3.0 (GNU GPLv3). See the [LICENSE](LICENSE) file for details.

## Bill of Materials (BOM)

<center><img src="3dprint.jpg" alt="3D Printed Parts" width="50%"></center>

I listed the Amazon links in the .cpp file if you want to buy the parts. These are not affiliate links. You can buy these anywhere.

1. ESP32 Development Board
2. AD8317 RF Power Detector
3. TP4056 Lithium Battery Charge Controller
3.7V Lithium-ion Battery
4. Boost Converter (3.3V to 9V)
5. OLED Display (I2C, 128x64)
6. Potentiometer (10k)
7. Piezo Buzzer
8. Power Switch

## Build and hardware safety

The original build and wiring instructions contain conflicting power-circuit descriptions. They have been withdrawn pending verification against the exact board variants and manufacturers' specifications. Do not treat the original wiring as a validated electrical schematic.

Before connecting power, have the power circuit, battery protection, charging arrangement, and all voltage limits verified by a qualified person. The bare AD8317 and a regulator-equipped module are not interchangeable.

Firmware build (no hardware connection required):

```sh
git clone https://github.com/Arimanevil/rfhunter.git
cd rfhunter
pio run
```

## Maintenance changes

- OLED startup checks for an I2C acknowledgement and guards subsequent display accesses.
- The ten display bars fit the 128-pixel screen and no longer overlap the text.
- Raw ADC counts and relative indication replace unsupported voltage and dBm estimates.
- The original RF calculation and buzzer behavior remain unchanged.

## Firmware validation checklist

- Compile successfully with PlatformIO.
- Verify the display layout on a correctly assembled device.
- Check that a missing OLED does not cause invalid display-buffer access.
- Verify raw ADC readings and relative indication are labeled correctly.
- Confirm the existing control and buzzer behavior has not regressed.

## Usage

1. Power on only after hardware wiring and voltage limits have been verified.
2. The OLED display shows a relative RF indication, not calibrated dBm.
3. Use the potentiometer to adjust the sensitivity
4. The piezo buzzer will sound when strong RF signals are detected

## Improvements and Feedback

We're always looking for ways to improve this project. If you have any ideas or suggestions, please feel free to open an issue or submit a pull request on our GitHub repository.

If you build your own RF Signal Scanner based on this project, we'd love to see it! Please share your creation on Twitter/X and tag @rogerscissp. Your feedback and experiences are valuable to the community!

Happy building!

Matthew Rogers

> The best idea for a date, his and hers RF Hunters!

<center>
<img src="v4date.gif" alt="RFHunter V4.0" width="50%">
</center>