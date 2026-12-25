"""Range tester board for the shared indoor case with a 36 mm bay. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# The clamp for the screen and the switch hangs 7.5 mm above the board from x -38 to 13. The XIAO lies under its
# opening, and the plugs and the LoRa board stand to the right of it. The notch lets the battery wires come up.
b = Board("range_tester", "LoRa range tester board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 48.0), (39.0, 48.0), (39.0, 70.4), (32.4, 70.4), (32.4, 76.7), (-32.4, 76.7)],
          radius=0.6, holes=[(-21.0, 43.9, 2.2), (29.6, 43.9, 2.2), (-21.0, 73.6, 2.2), (29.6, 73.6, 2.2)],
          notes=["Pins as in range_tester.ino: D0 button to GND, with the XIAO's own pull-up. D6 screen SDA, D7 screen SCL.", "The screen module brings its own pull-ups for SDA and SCL."])
b.core(xiao=(-17.0, 58.6), wio=(29.8, 59.3), rot=0, d0="BUTTON", d6="SDA", d7="SCL")
b.battery(plug=(16.6, 45.0), fet=(8.4, 46.4), res=(3.4, 46.4), plug_rot=90)
b.radio_caps(c10u=(26.3, 62.6), c100n=(31.1, 62.6))
b.jst("J2", "XH", 2, "BUTTON", {1: "BUTTON", 2: "GND"}, (16.6, 52.4), 90, None, "Push button")
b.jst("J3", "XH", 4, "SCREEN", {1: "GND", 2: "+3V3", 3: "SCL", 4: "SDA"}, (16.6, 61.6), 90, {1: "GND", 2: "VCC", 3: "SCL", 4: "SDA"}, "Screen (OLED 0.96 inch, SSD1306)")
run(b)
