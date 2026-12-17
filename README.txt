CSC 4710 Final Project Fall '26
Anthony Tung-Nachtrab

To compile and run:
  mkdir build
  cd build
  cmake ..
  cmake --build .
  ./debug/P3Base.exe

WASD: Camera movement
R: Toggle flight (whether camera is grounded)
P: Increase camera movement speed
Hold Z: Show wireframes
ESC: Close program

Program first spawns in an urban area. Buildings get less tall and dense as you move away from the spawn point, eventually leading to a forested area. The forest gets more dense the further away from the spawn point you travel.
Groups of wind turbines spawn uncommonly in less densely filled forested blocks. 
There is also a somewhat uncommon chance for a sunflower to spawn in forested areas. Colliding with a sunflower causes the skybox to cycle through various types of weather. (If the camera movement speed is too high, the camera may jump past the object without actually colliding, and so this should be done on a lower camera movement speed.)
