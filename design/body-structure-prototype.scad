// Zi Goalkeeper Ball Machine - body structure prototype v1
// OpenSCAD parametric model, all units mm.
// Change the parameters below and re-render to resize the prototype.

ball_d = 220;
wheel_d = 200;
wheel_w = 60;
gap = 190;              // adjustable 170-205 on the real machine
base_w = 700;
base_l = 700;
ball_height = 600;
tube = 30;

wheel_centre = gap / 2 + wheel_d / 2;   // 195 from centre line

module tube_x(len) cube([len, tube, tube]);
module tube_y(len) cube([tube, len, tube]);
module tube_z(len) cube([tube, tube, len]);

// ---- base frame ----
color("DimGray") {
    translate([-base_w/2, -base_l/2, 150]) tube_x(base_w);
    translate([-base_w/2,  base_l/2 - tube, 150]) tube_x(base_w);
    translate([-base_w/2, -base_l/2, 150]) tube_y(base_l);
    translate([ base_w/2 - tube, -base_l/2, 150]) tube_y(base_l);
    for (x = [-base_w/2, base_w/2 - tube])
        for (y = [-base_l/2, base_l/2 - tube])
            translate([x, y, 0]) tube_z(150);
    // turntable plate
    translate([-260, -260, 185]) cube([520, 520, 12]);
    // head posts
    translate([-250, -15, 197]) tube_z(380);
    translate([ 220, -15, 197]) tube_z(380);
}

// ---- battery / power supply, low centre ----
color("SlateGray")
    translate([-140, -110, 185]) cube([280, 220, 110]);

// ---- shooting wheels (vertical axes) and motors ----
for (side = [-1, 1]) {
    color("Black")
        translate([side * wheel_centre, 80, ball_height - wheel_w/2])
            cylinder(h = wheel_w, d = wheel_d, $fn = 64);
    color("SteelBlue")
        translate([side * wheel_centre, 80, ball_height - wheel_w/2 - 120])
            cylinder(h = 120, d = 110, $fn = 32);
}

// ---- ball ----
color("Orange")
    translate([0, 80, ball_height]) sphere(d = ball_d, $fn = 48);

// ---- hopper rails and queued balls ----
color("DimGray") {
    translate([-135, -430, ball_height - 60]) cube([20, 380, 20]);
    translate([ 115, -430, ball_height - 60]) cube([20, 380, 20]);
}
color("Gold", 0.55)
    for (i = [0, 1])
        translate([0, -180 - i * 225, ball_height]) sphere(d = ball_d, $fn = 32);

// ---- guard frame around wheels ----
color("Gray", 0.35) {
    translate([-315, -60, ball_height + 90]) cube([630, 320, 8]);   // top
    translate([-315, -60, ball_height - 190]) cube([8, 320, 290]);  // left
    translate([ 307, -60, ball_height - 190]) cube([8, 320, 290]);  // right
}
