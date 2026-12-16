#!/usr/bin/env python3
"""Generate dimensioned prototype drawings (front / top / side)."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, FancyArrowPatch, Polygon
import os

OUT = os.path.join(os.path.dirname(__file__), "body-structure-prototype.png")
STEEL, WHEEL, BALL, ACCENT = "#37474f", "#263238", "#f9a825", "#c62828"


def dim(ax, x1, y1, x2, y2, text, offset=28):
    ax.annotate("", xy=(x1, y1), xytext=(x2, y2),
                arrowprops=dict(arrowstyle="<->", color=ACCENT, lw=1.2))
    ax.text((x1 + x2) / 2, (y1 + y2) / 2 + offset, text, ha="center",
            va="bottom", fontsize=9, color=ACCENT, weight="bold")


def front(ax):
    ax.set_title("FRONT VIEW", weight="bold")
    # base + legs
    ax.add_patch(Rectangle((-350, 120), 700, 35, fc=STEEL))
    for x in (-320, 285):
        ax.add_patch(Rectangle((x, 0), 35, 120, fc=STEEL))
    ax.add_patch(Circle((-300, 45), 45, fc="none", ec=WHEEL, lw=5))
    ax.add_patch(Circle((300, 45), 45, fc="none", ec=WHEEL, lw=5))
    # turntable + posts
    ax.add_patch(Rectangle((-260, 155), 520, 25, fc="#78909c"))
    for x in (-250, 215):
        ax.add_patch(Rectangle((x, 180), 35, 370, fc=STEEL))
    # head guard frame
    ax.add_patch(Rectangle((-315, 430), 630, 330, fc="none", ec=STEEL, lw=4))
    # wheels (edge view) + ball
    for x in (-195, 195):
        ax.add_patch(Rectangle((x - 100, 565), 200, 60, fc=WHEEL))
        ax.add_patch(Rectangle((x - 55, 400), 110, 70, fc="#546e7a"))
    ax.add_patch(Circle((0, 595), 110, fc=BALL, ec="#6d4c00", lw=2))
    ax.text(0, 595, "BALL\nØ220", ha="center", va="center", fontsize=9, weight="bold")
    dim(ax, -95, 790, 95, 790, "gap 190 adj. 170-205")
    dim(ax, -350, -75, 350, -75, "700", offset=-42)
    ax.text(330, 595, "wheel\nØ200 x 60", fontsize=9, va="center")
    ax.text(330, 435, "motor\n24V 250W", fontsize=9, va="center")
    ax.set_xlim(-430, 520); ax.set_ylim(-150, 860); ax.set_aspect("equal"); ax.axis("off")


def top(ax):
    ax.set_title("TOP VIEW  (ball shoots up)", weight="bold")
    ax.add_patch(Rectangle((-350, -330), 700, 660, fc="none", ec=STEEL, lw=3))
    for x in (-195, 195):
        ax.add_patch(Circle((x, 120), 100, fc=WHEEL))
        ax.add_patch(Circle((x, 120), 18, fc="white"))
    ax.add_patch(Circle((0, 120), 110, fc=BALL, ec="#6d4c00", lw=2))
    ax.add_patch(FancyArrowPatch((0, 250), (0, 390),
                                 arrowstyle="-|>", mutation_scale=28, color=ACCENT, lw=3))
    # hopper rails behind
    for x in (-125, 105):
        ax.add_patch(Rectangle((x, -330), 20, 340, fc=STEEL))
    for y in (-260, -60):
        ax.add_patch(Circle((0, y), 105, fc="none", ec=BALL, lw=2, ls="--"))
    ax.text(0, -160, "hopper\n5 balls", ha="center", fontsize=9)
    dim(ax, -195, -395, 195, -395, "wheel centres 390", offset=-42)
    ax.text(-345, 355, "mesh guard all round wheels", fontsize=9)
    ax.set_xlim(-430, 430); ax.set_ylim(-470, 450); ax.set_aspect("equal"); ax.axis("off")


def side(ax):
    ax.set_title("SIDE VIEW  (ball shoots right)", weight="bold")
    ax.add_patch(Rectangle((-330, 120), 660, 35, fc=STEEL))
    for x in (-300, 265):
        ax.add_patch(Rectangle((x, 0), 35, 120, fc=STEEL))
    ax.add_patch(Circle((-285, 50), 50, fc="none", ec=WHEEL, lw=5))
    # tilt head
    head = Polygon([(-90, 430), (250, 520), (250, 800), (-90, 710)],
                   closed=True, fc="none", ec=STEEL, lw=4)
    ax.add_patch(head)
    ax.add_patch(Circle((80, 615), 105, fc=BALL, ec="#6d4c00", lw=2))
    ax.add_patch(FancyArrowPatch((210, 660), (390, 730),
                                 arrowstyle="-|>", mutation_scale=28, color=ACCENT, lw=3))
    ax.text(300, 760, "tilt -5° to +35°", fontsize=9, color=ACCENT, weight="bold")
    # hopper chute
    chute = Polygon([(-360, 760), (-80, 640), (-80, 560), (-360, 680)],
                    closed=True, fc="#ffe082", ec=STEEL)
    ax.add_patch(chute)
    ax.text(-300, 700, "chute", fontsize=9, rotation=-18)
    # pivot + screw jack + battery
    ax.add_patch(Circle((40, 500), 16, fc=ACCENT))
    ax.plot([-170, -40], [180, 560], color=STEEL, lw=7)
    ax.text(-255, 360, "screw\njack", fontsize=9)
    ax.add_patch(Rectangle((-140, 165), 280, 105, fc="#455a64"))
    ax.text(0, 218, "battery / PSU\nlow centre", ha="center", va="center",
            color="white", fontsize=9)
    ax.text(-360, 830, "overall approx. 850 long x 700 wide x 950 high", fontsize=9)
    ax.set_xlim(-430, 470); ax.set_ylim(-80, 900); ax.set_aspect("equal"); ax.axis("off")


fig, axes = plt.subplots(1, 3, figsize=(18, 7))
for ax, fn in zip(axes, (front, top, side)):
    fn(ax)
fig.suptitle("Zi Goalkeeper Ball Machine - Body Structure Prototype v1 (all mm)",
             fontsize=15, weight="bold")
fig.tight_layout(rect=(0, 0, 1, 0.94))
fig.savefig(OUT, dpi=160)
print(OUT)
