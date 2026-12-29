# Ember | ESP32 rover for clearing dry leaf litter

[Engineering report](docs/engineering-report.pdf) · [Mechanical models](media/README.md) · [Full case study](https://matthewsakhno.com/ember-wildfire-rover/) · [Team demo](https://devpost.com/software/soon-2026) · [Portfolio](https://github.com/MatthewSak/engineering-portfolio)

![The Ember prototype at SOON with its aluminium arm, phone mount and collection bin](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-demo-1800.webp)

*The assembled rover paired a rotating scoop arm with a phone mounted above the chassis.*

| | |
|---|---|
| **My role** | Mechanical design, fabrication, electronics, and embedded control |
| **Build** | ESP32 · independent wheel drive · aluminium arm · printed mounts |
| **Result** | Assembled prototype and separate perception and simulation demos · Best Startup at SOON Fall 2026 |

## What I built

The immediate problem was getting a scoop close enough to the ground to capture loose leaves. I built a bearing-supported rotating base and a lifting arm that could reach past the wheels and turn toward the collection bin. A direct-mounted scoop reduced the number of printed joints I needed to align.

![The assembled Ember rover on grass with the aluminium arm extended in front of the collection bin](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-outdoors.webp)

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

[Engineering report (PDF)](docs/engineering-report.pdf) · [Report source (Markdown)](docs/engineering-report.md)

- [Original project media and mechanical viewer files](media/README.md)
