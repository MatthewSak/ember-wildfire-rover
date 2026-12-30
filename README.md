# Ember | ESP32 rover for clearing dry leaf litter

I built Ember’s Wi-Fi-controlled chassis and pan-and-lift scoop arm for a team prototype exploring wildfire prevention by clearing dry leaf litter.

[Rotate the 3D model](https://matthewsakhno.com/ember-wildfire-rover/#cad) · [Editable CAD and STL](cad/README.md) · [ESP32 firmware](firmware/README.md) · [Engineering report](docs/engineering-report.pdf) · [Team demo](https://devpost.com/software/soon-2026) · [Full case study](https://matthewsakhno.com/ember-wildfire-rover/)

![The Ember prototype at SOON with its aluminium arm, phone mount and collection bin](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-demo-1800.webp)

*The assembled rover paired a rotating scoop arm with a phone mounted above the chassis.*

| | |
|---|---|
| **My role** | Mechanical design, fabrication, electronics, and embedded control |
| **Build** | ESP32 · independent wheel drive · aluminium arm · printed mounts |
| **Result** | Assembled prototype and separate perception and simulation demos · Best Startup at SOON Fall 2026 |

## Run the host checks

From the repository root, use Bash and a C++17 compiler. The checks exercise command ordering, the wheel timeout, and drive and servo logic without an ESP32.

```bash
bash firmware/tests/run.sh
```

[Build the ESP32 sketch](firmware/README.md#build-and-test) · [GitHub Actions results](https://github.com/MatthewSak/ember-wildfire-rover/actions/workflows/host-tests.yml)

## What I built

The immediate problem was getting a scoop close enough to the ground to capture loose leaves. I built a bearing-supported rotating base and a lifting arm that could reach past the wheels and turn toward the collection bin. A direct-mounted scoop reduced the number of printed joints I needed to align.

![The assembled Ember rover on grass with the aluminium arm extended in front of the collection bin](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-outdoors.webp)

## Building the prototype at SOON

We made trips to Home Depot and a local RC shop during the build. We found wheels locally before the shop closed and used the Aurora library to print replacement parts. I designed a flat printed bracket to mount a purchased phone holder on the wooden deck and revised the bracket for a faster print.

I checked the wheel direction with the rover lifted and used a multimeter to confirm that the PWM driver input changed when I held a dashboard command. The manual controller let me debug the chassis and arm independently while the team integrated navigation.

## Mechanical layout

![Labeled rover CAD showing the collection bin, pan and lift mechanism, aluminum arm, scoop and wheels](media/ember-mechanical-layout-en.webp)

The drawing shows the early integration CAD. Material colors follow the prototype photos. [Rotate the interactive model](https://matthewsakhno.com/ember-wildfire-rover/#cad).

## Hardware and control architecture

```mermaid
flowchart LR
    Browser["Bench Wi-Fi dashboard"] -->|"Jog commands"| MCU["ESP32 manual controller"]
    MCU -->|"Wheel PWM"| Wheels["Left and right motor drivers"]
    Wheels --> Drive["Rover wheels"]
    MCU -->|"Servo PWM"| Servos["Pan and lift servos"]
    Servos --> Arm["Bearing-supported aluminium scoop arm"]
    Phone["Phone on deck mount"] --> Maps["Team perception and navigation"]
```

The dashboard drives the hardware used during bring-up. The phone and navigation software are part of the team system.

## How the wheels stop when commands stop

I wired the wheel drivers and servo supply and wrote controls for the ESP32. A Wi-Fi dashboard let me jog the wheels and arm independently during bring-up. In the manual test firmware, the ESP32 stopped the wheels locally after 500 ms without a fresh command. Sequence numbers let the controller reject a delayed move that was older than a stop it had already received. [Hardware and controls](https://matthewsakhno.com/ember-wildfire-rover/)

```mermaid
stateDiagram-v2
    state "Wheels stopped" as stopped
    state "Wheels under drive control" as drive
    stopped --> drive: New movement command
    stopped --> stopped: Delayed move older than last stop
    drive --> stopped: Stop command
    drive --> stopped: 500 ms without a fresh command
```

## What we demonstrated

| Check | Evidence |
|---|---|
| Hardware bring-up | I verified wheel direction and the local command timeout on the assembled rover. |
| Outdoor perception | The standalone phone test recorded leaf detections outdoors. [iPhone demo](https://matthewsakhno.com/ember-leaf-perception-demo/) |
| Navigation and collection sequence | The team's browser simulator exercised approaches, obstacle corridors, retries, and dumping. |
| Integrated outdoor collection | A planned trial would count successful pickups, missed targets, and obstacle stops. |

Leon Si built the mobile app. Parth Jairam and Donald Lee worked on the team software, including mapping and navigation. [SOON submission and award](https://devpost.com/software/soon-2026)

## Engineering report and project files

[Engineering report (PDF)](docs/engineering-report.pdf) · [LaTeX source](docs/engineering-report.tex)

- [Editable STEP and print meshes](cad/README.md)
- [ESP32 bench-controller source and tests](firmware/README.md)
- [Original project media and mechanical viewer files](media/README.md)

[All projects](https://github.com/MatthewSak/engineering-portfolio)
