"""Tank sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# An L beside the ultrasonic board, which keeps its place on the tray (x -33 to 9, y -19 to 10)
b = Board("tank_sensor", "Tank sensor board", version="0.2", date="2026-12-26",
          outline=[(9.2, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 10.3), (9.2, 10.3, 0)],
          texts=[("SOLAR", -6.6, 19.3, {"size": 0.8})],
          notes=["Pins as in tank_sensor.ino: D0 sensor power (LOW = on), D6 trigger, D7 echo."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="SENSOR_ON", d6="TRIG", d7="ECHO")
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Power switch for the ultrasonic board"
b.pnp_switch(2, "SENSOR_ON", "SENSOR_PWR", q=(21.5, -12.4), rb=(24.9, -12.4), rp=(27.5, -12.4), rb_rot=90, rp_rot=90, block=B)
# 4.7 k and not 1 k at the base: the transistor then lets only about 0.05 to 0.17 A through while the two
# capacitors below fill up, and still gives the ultrasonic board its 30 mA
for part in b.parts:
    if part.ref == "R4": part.value, part.mpn, part.note = "4.7k", "4.7k 1% 0805", "Resistor 4.7k, 0805"
# Two ceramic 47 uF in place of the 100 uF electrolytic one: lower, and no polarity to get wrong
b.cap("C3", "47uF", {1: "SENSOR_PWR", 2: "GND"}, (24.6, -4.2), 0, "1206", "X5R 10 V", B)
b.cap("C4", "47uF", {1: "SENSOR_PWR", 2: "GND"}, (24.6, -6.9), 0, "1206", "X5R 10 V", B)
b.wires("J4", 4, "SENSOR", {1: "SENSOR_PWR", 2: "TRIG", 3: "ECHO", 4: "GND"}, (11.0, -5.2), 0, {1: "V+", 2: "TR", 3: "EC", 4: "G"}, "Ultrasonic board (JSN-SR04T or AJ-SR04M)")
b.radio_caps(c10u=(28.5, -5.0), c100n=(24.6, -9.2), rot10=90)
run(b)
