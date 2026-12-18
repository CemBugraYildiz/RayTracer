# RayTracer
a software ray tracer project: 
- is written in C++ using the provided framework and setup created with CMake. 
- contains the following features: 
- ray-primitive intersection tests for implicit spheres, implicit planes and triangles. 
- supports rendering triangle meshes (from .obj) with triangle culling, which can be set 
via a cull mode (front-face, back-face or no culling). 
- interactive perspective camera using the controls defined later in this document. 
- point/omni and directional light support with hard shadows. 
- physically based material using Cook-Torrance **BRDF**.  
- non-physically based material using Phong Specular **BRDF** and Lambert Diffuse **BRDF**. 
- basic acceleration structure support using single level **AABB** with custom slab test 
code.
