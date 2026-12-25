"""Tank sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# An L beside the ultrasonic board, which keeps its place on the tray (x -33 to 9, y -19 to 10)
b = Board("tank_sensor", "Tank sensor board",
          outline=[(9.4, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 10.3), (9.4, 10.3, 0)],
          texts=[("SOLAR", -6.6, 19.3, {"size": 0.8})],
          notes=["Pins as in tank_sensor.ino: D0 sensor power (LOW = on), D6 trigger, D7 echo."])
b.core(xiao=(21.6, 9.6), wio=(21.6, -9.0), rot=-90, d0="SENSOR_ON", d6="TRIG", d7="ECHO")
b.battery(plug=(-15.3, 14.0), fet=(15.2, 10.4), res=(15.4, 6.8))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(17.6, -6.4), schottky=(21.2, -6.4), zener_rot=90, schottky_rot=90)
B = "Power switch for the ultrasonic board"
b.pnp_switch(2, "SENSOR_ON", "SENSOR_PWR", q=(22.4, -12.4), rb=(25.8, -12.4), rp=(28.4, -12.4), rb_rot=90, rp_rot=90, block=B)
# Two ceramic 47 uF in place of the 100 uF electrolytic one: lower, and no polarity to get wrong
b.cap("C3", "47uF", {1: "SENSOR_PWR", 2: "GND"}, (25.5, -4.2), 0, "1206", "X5R 10 V", B)
b.cap("C4", "47uF", {1: "SENSOR_PWR", 2: "GND"}, (25.5, -6.9), 0, "1206", "X5R 10 V", B)
b.wires("J4", 4, "SENSOR", {1: "SENSOR_PWR", 2: "TRIG", 3: "ECHO", 4: "GND"}, (12.2, -5.2), 0, {1: "V+", 2: "TR", 3: "EC", 4: "G"}, "Ultrasonic board (JSN-SR04T or AJ-SR04M)")
b.radio_caps(c10u=(29.4, -5.0), c100n=(25.5, -9.2), rot10=90)
run(b)
