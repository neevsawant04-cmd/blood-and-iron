shader_type canvas_item;
uniform vec4 arc_color : source_color=vec4(1.0,0.2,0.1,0.35);
uniform float arc_degrees=120.0;
uniform float sight_radius=0.35;
void fragment(){vec2 d=UV-vec2(0.5);float inside=step(length(d),sight_radius)*step(abs(atan(d.y,d.x)),radians(arc_degrees*0.5));COLOR=arc_color*inside;}
