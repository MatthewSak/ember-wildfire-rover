# Published Ember mechanical meshes

These files preserve two of Matthew Sakhno’s CAD views from the Ember case study. The pan-and-lift assembly shows how the bearing supports the rotating shaft. The direct scoop view shows how the scoop mounts to the square tube, with outlines for the servo and mounting hardware. [Interactive views and build notes](https://matthewsakhno.com/ember-wildfire-rover/)

| File | Version | Vertices | Triangles |
|---|---:|---:|---:|
| [Pan-and-lift assembly](ember-pan-lift-v1.sparkmesh) | 2 | 32,114 | 31,444 |
| [Direct scoop](ember-direct-scoop-v1.sparkmesh) | 2 | 37,918 | 36,966 |

The files use the website viewer’s binary display format. The header begins with `SPKM` and contains the format version, vertex count, and index count as little-endian 32-bit values. The payload holds float32 position, normal, and color arrays followed by 32-bit triangle indices. Each online view uses its own display scale. [Case study and browser viewer](https://matthewsakhno.com/ember-wildfire-rover/)
