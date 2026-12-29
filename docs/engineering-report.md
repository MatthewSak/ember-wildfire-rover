# Ember rover engineering report

Matthew Sakhno designed and fabricated the rover, wired the controls, and wrote the ESP32 firmware for his hardware work. Leon Si built the mobile app. Parth Jairam and Donald Lee contributed to the team software, including mapping and navigation. Ember won Best Startup at SOON Fall 2026. [Published build log](https://matthewsakhno.com/ember-wildfire-rover/) · [Team submission](https://devpost.com/software/soon-2026)

## Design problem

The team wanted to test whether a small vehicle could collect dry leaves near buildings. A phone supplied perception and motion tracking. The physical rover needed to reach a low pile in front of its wheels, close a scoop, then turn the scoop toward a rear bin. My work focused on the mechanical and electrical interfaces that make those actions possible. [Project scope](https://matthewsakhno.com/ember-wildfire-rover/)

## Mechanical architecture

| Component | Purpose | Engineering decision |
|---|---|---|
| Pan-and-lift base | Turn and raise the arm | A bearing supports the rotating shaft. Separate servos turn the shaft and lift the arm. |
| Aluminium arm | Reach the ground in front of the wheels and turn toward the rear bin | A square tube forms the main arm member. Printed supports locate the drive and lift components. |
| Direct-mounted closing scoop | Collect loose leaves and carry them to the bin | Clamping the scoop to the square tube reduced the number of printed interfaces and joints to align. |
| Phone mount and bin | Keep perception above the chassis while carrying the collected material | The assembled layout places the phone above the drive base and the bin behind the rotating arm. |

I modeled an articulated elbow and the simpler direct scoop mount. The original CAD views show the choices made during design, and the outdoor build photo shows the assembled prototype. The [pan-and-lift and direct scoop meshes](../media/) are the published visual models. Each browser view uses its own display scale. [CAD and prototype views](https://matthewsakhno.com/ember-wildfire-rover/)

## Embedded control and fault handling

I wired independent left and right wheel control and separate servo outputs around the ESP32. A Wi-Fi dashboard let me jog those outputs while the phone navigation was being integrated. This made a reversed wheel or loose connection a local hardware check. [Control bring-up](https://matthewsakhno.com/ember-wildfire-rover/)

In my manual test firmware, fresh commands had a 500 ms timeout. The ESP32 stopped the wheels when the timeout elapsed. Sequence numbers let the controller reject a delayed move that followed a newer stop. The team’s Bluetooth wheel controller also enforced a local timeout. The phone’s autopilot handled loss of pose or depth independently. [Published fault-handling notes](https://matthewsakhno.com/ember-wildfire-rover/)

## Perception, navigation, and test evidence

At close range a leaf pile can drop below the camera’s view. The team’s iPhone app ran OWL-ViT on-device and combined repeated detections with camera pose and available depth. Persisting a target on a ground map gave the navigation system a location to approach after the pile left the image. [Outdoor perception demo](https://matthewsakhno.com/ember-leaf-perception-demo/)

| Check | Evidence |
|---|---|
| Wheel direction and timeout | Checked during bring-up on the assembled rover |
| Outdoor phone perception | The separate outdoor test showed detections in the iPhone app |
| Navigation sequence | Repeatable browser simulation scenarios covered approaches, obstacle corridors, retries, returning to a pile, and dumping |
| End-to-end outdoor collection | The next planned hardware experiment was to count successful pickups, missed piles, and runs stopped by obstacles |

The phone and browser simulator shared the team’s TypeScript navigation code. The published hardware, perception, and simulator evidence should each be used for the stage it documents. [Validation and next hardware test](https://matthewsakhno.com/ember-wildfire-rover/)

## Project materials

The local meshes document Matthew’s mechanical contribution. The team’s perception and mapping presentation is available through the team submission and Matthew’s case study. Consult the respective project authors about redistribution of team files. [Team submission](https://devpost.com/software/soon-2026)
