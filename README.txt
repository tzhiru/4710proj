CSC 4710 Program 4
Anthony Tung-Nachtrab

The camera moves with WASD. Pitch and yaw supported via cursor movement.
Spline tour is triggered by the G key (currently only works once). The camera is fixed to look at the comm tower during the tour.
The R key toggles whether the camera is grounded (to y = 0) or able to fly around in the air. The program starts with the camera grounded.

Since the scene is outside, I used a directional light as if it were the sun.

The trees have two textures, one for the trunk and one for the leaves.
Skybox is implemented using a textured sphere, and it follows the camera's position. (Currently, the objects in the scene can move through the skybox and get covered up if you move far enough away. I plan to fix this with depth testing later.)

While I haven't started on the main parts of my final project, I used this assignment to get most of the preliminary preparing out of the way. I decluttered main.cpp and reorganized a lot of functions into other files, so the main file is easier to work in. I also made a class for loaded meshes that includes the loader function, the mesh's max and min extents, and other variables and updated all my code to use the classes in order to get rid of the large amount of miscellaneous variables that would be used otherwise. 