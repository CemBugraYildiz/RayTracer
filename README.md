# RayTracer
a software ray tracer
The project: 
- is written in C++ using the provided framework and setup created with CMake. 
- contains the following features: 
o ray-primitive intersection tests for implicit spheres, implicit planes and triangles. 
o supports rendering triangle meshes (from .obj) with triangle culling, which can be set 
via a cull mode (front-face, back-face or no culling). 
o interactive perspective camera using the controls defined later in this document. 
o point/omni and directional light support with hard shadows. 
o physically based material using Cook-Torrance **BRDF**.  
o non-physically based material using Phong Specular **BRDF** and Lambert Diffuse **BRDF**. 
o basic acceleration structure support using single level **AABB** with custom slab test 
code.
