## Procedurally Generated City + Infinite Forest // CSC 4710 Final Project

![GIF of wind turbines in a forest spinning.](/website/optimized.gif)

### Project Description
For this project, I was interested in creating a simple way to do procedural generation and an infinitely large space. I also didn't want it to all be the same scene, so I created both a city area and a forest biome.

This project uses simple procedural generation to create a city surrounded by an infinite forest. 12 chunks are generated in a 4x4 grid at a time. The camera is locked within the 4 chunks around the origin, while the chunks move and are replaced to give the illusion that the camera can move infinitely in any direction.

When the camera reaches a set distance on the x or z axis, its x or z position is set back to 0, while the chunks shift accordingly. The chunks are generated based off of the distance the camera (would be) travelling from the origin (incremented when the camera reaches the threshold).

The city scene is generated when the distance value is lower than a set threshold. As the value increases, the buildings in the new generated city chunks become smaller and less densely populated, and the building textures change accordingly. When the value passes that threshold, the city ends and a forest begins. The trees start out sparse, but spawn more and denser the more distance is travelled.

All the chunks and their scenes are randomly seeded, so the program will look different every time it is run. 

<div class="section">
        <h3>Images</h3>
		<img
		  src="/website/tallcity.png"
		  alt="Tall skyscrapers"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/tallcity2.png"
		  alt="Tall skyscrapers"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/lowcity.png"
		  alt="Smaller city buildings"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/lowcity2.png"
		  alt="Smaller city buildings with trees along the road"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/lowcity3.png"
		  alt="Smaller city buildings with trees along the road"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/lighttrees.png"
		  alt="Trees"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/sunflower.png"
		  alt="A sunflower in a dense forest"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/turbines.png"
		  alt="Wind turbines in a forest"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/trees.png"
		  alt="Trees"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/trees2.png"
		  alt="Trees"
		  style="width: 45%; height: auto"
		/>
	    <img
		  src="/website/tubines2.png"
		  alt="Wind turbines in a forest"
		  style="width: 45%; height: auto"
		/>
		<img
		  src="/website/densetrees.png"
		  alt="Trees"
		  style="width: 45%; height: auto"
		/>
</div>

### Details
The wind turbines have a medium-low chance to spawn in forested chunks. They spawn in groups and are hierarchically animated.

The sunflowers have a low chance to spawn in forested chunks. If the program detects that the camera has collides with a sunflower, the skybox will change textures, making it seem like the weather is changing. The skybox cycles between 4 set weather conditions (foggy, overcast, lightly cloudy, and sunset).

While I had limited time to work on this project, I would have liked to have added more variance in terms of objects that could spawn and more detail in how the scenes look, such as different types of trees and plants, mountains/valleys, and improvements on the ways buildings are arranged when generated.

### Compile + Run
    mkdir build
    cd build
    cmake ..
    cmake --build .
    ./debug/P3Base.exe

### Controls
- **WASD:** Camera movement  
- **R:** Toggle flight (whether or not camera is grounded)  
- **P:** Increase camera movement speed (cycles between 4 speeds)  
- **Hold Z:** Show wireframes  
- **Move mouse:** Move viewing direction  
- **ESC:** Close program  

### Features List
- Blinn Phong lighting/shading
- Collision detection
- Skybox
- Procedural generation
- Hierarchical animation
- Textured meshes
- Infinitely rendering chunks
    
### Tech
- CMake
- OpenGL
- GLSL
- GLM
- GLFW
- GLAD
- TinyObjLoader
- [Poisson Disk Generator](https://github.com/corporateshark/poisson-disk-generator): used for the generation and positioning of buildings

### References + Resources
- [Learn OpenGL](https://learnopengl.com/)
- [Graphics Compendium](https://graphicscompendium.com)
- [ambientCG](https://ambientcg.com/): fantastic source for free assets and textures
