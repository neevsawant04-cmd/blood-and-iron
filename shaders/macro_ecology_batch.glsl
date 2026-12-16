#version 450
layout(local_size_x=32,local_size_y=8,local_size_z=1) in;
struct Squad { uint province; uint strength; float supplies; float morale; };
layout(set=0,binding=0,std430) buffer Squads { Squad squads[]; } state;
layout(push_constant) uniform Params { uint squad_count; float seasonal_supply_delta; float weather_morale_delta; } p;
void main(){uint i=gl_GlobalInvocationID.x+gl_GlobalInvocationID.y*gl_NumWorkGroups.x*32;if(i>=p.squad_count)return;state.squads[i].supplies=max(0.0,state.squads[i].supplies+p.seasonal_supply_delta);state.squads[i].morale=clamp(state.squads[i].morale+p.weather_morale_delta,0.0,1.0);}
