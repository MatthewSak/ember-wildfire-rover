# Published Ember mechanical meshes

These files preserve the three mechanical CAD views in Matthew Sakhno’s Ember case study. Matthew designed and fabricated the rover and modeled the two arm arrangements. The early rover concept shows the chassis, articulated elbow, phone mount and rear bin. The pan-and-lift assembly shows how the bearing supports the rotating shaft. The direct scoop view shows how the scoop clamps to the square tube. [Interactive views and build notes](https://matthewsakhno.com/ember-wildfire-rover/)

| File | Version | Vertices | Triangles | Published source |
|---|---:|---:|---:|---|
| [Early rover concept](ember-rover-concept-v1.sparkmesh) | 2 | 113,818 | 111,680 | [Rover concept mesh](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-rover-concept-v1.sparkmesh) |
| [Pan-and-lift assembly](ember-pan-lift-v1.sparkmesh) | 2 | 32,114 | 31,444 | [Pan-and-lift mesh](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-pan-lift-v1.sparkmesh) |
| [Direct scoop](ember-direct-scoop-v1.sparkmesh) | 2 | 37,918 | 36,966 | [Direct scoop mesh](https://matthewsakhno.com/portfolio-assets/ember-20261027/ember-direct-scoop-v1.sparkmesh) |

The files use the website viewer’s binary display format. The header begins with `SPKM` and contains the format version, vertex count, and index count as little-endian 32-bit values. The payload holds float32 position, normal, and color arrays followed by 32-bit triangle indices. Each mesh has its own display scale. Assembly dimensions and tolerances require the original manufacturing model. [Case study and browser viewer](https://matthewsakhno.com/ember-wildfire-rover/)
