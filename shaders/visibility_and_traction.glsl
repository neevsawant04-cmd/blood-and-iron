#version 450
layout(local_size_x=32,local_size_y=8,local_size_z=1) in;
layout(set=0,binding=0,r32f) uniform image2D visibility_grid;
layout(set=0,binding=1,r32f) uniform image2D traction_grid;
layout(push_constant) uniform Params { ivec2 grid_size; vec2 observer; float radius; float floor_friction; float smoke_density; } p;
void main(){ivec2 c=ivec2(gl_GlobalInvocationID.xy);if(any(greaterThanEqual(c,p.grid_size)))return;vec2 d=vec2(c)-p.observer;float a=atan(d.y,d.x);float cone=abs(a)<=1.04719755?1.0:0.0;float visibility=cone*clamp(1.0-length(d)/max(p.radius,1.0),0.0,1.0)*(1.0-p.smoke_density);imageStore(visibility_grid,c,vec4(visibility));imageStore(traction_grid,c,vec4(p.floor_friction));}
