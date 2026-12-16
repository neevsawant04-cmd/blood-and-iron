extends Control
const SAVE_PATH := "user://fighter.json"
const CREATOR := "res://scenes/CharacterCreator.tscn"
var fighter:Dictionary={}
var foe:Dictionary={}
var round_number:=0
var random:=RandomNumberGenerator.new()
var title_label:Label
var log:RichTextLabel
var bars:Dictionary={}
var buttons:HBoxContainer
var player_token:ColorRect
var foe_token:ColorRect
var finished:=false
func _ready()->void:
	random.randomize()
	if not FileAccess.file_exists(SAVE_PATH):get_tree().change_scene_to_file(CREATOR);return
	var file:=FileAccess.open(SAVE_PATH,FileAccess.READ);fighter=JSON.parse_string(file.get_as_text())
	if not fighter is Dictionary:get_tree().change_scene_to_file(CREATOR);return
	_build_ui();_new_round()
func _build_ui()->void:
	var bg:=ColorRect.new();bg.color=Color("#202523");bg.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(bg)
	var margin:=MarginContainer.new();margin.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);margin.add_theme_constant_override("margin_left",28);margin.add_theme_constant_override("margin_right",28);margin.add_theme_constant_override("margin_top",20);margin.add_theme_constant_override("margin_bottom",20);add_child(margin)
	var root:=VBoxContainer.new();root.add_theme_constant_override("separation",5);margin.add_child(root)
	var heading:=Label.new();heading.text="THE COURTYARD CRUCIBLE";heading.add_theme_font_size_override("font_size",27);root.add_child(heading)
	title_label=Label.new();root.add_child(title_label)
	for key in ["foe","arm","core","leg"]:
		var row:=HBoxContainer.new();var label:=Label.new();label.text={"foe":"Opponent footing","arm":"Arm guard stamina","core":"Core breath stamina","leg":"Leg root stamina"}[key];label.custom_minimum_size.x=190;row.add_child(label);var bar:=ProgressBar.new();bar.max_value=100;bar.show_percentage=true;bar.size_flags_horizontal=Control.SIZE_EXPAND_FILL;row.add_child(bar);root.add_child(row);bars[key]=bar
	var arena:=Control.new();arena.custom_minimum_size.y=145;root.add_child(arena)
	var floor:=ColorRect.new();floor.color=Color("#51483a");floor.anchor_top=0.55;floor.anchor_bottom=1.0;floor.anchor_right=1.0;arena.add_child(floor)
	var wall:=ColorRect.new();wall.color=Color("#303a35");wall.anchor_right=1.0;wall.anchor_bottom=0.55;arena.add_child(wall)
	player_token=ColorRect.new();player_token.color=Color("#c7b087");player_token.size=Vector2(42,82);player_token.position=Vector2(280,20);arena.add_child(player_token)
	foe_token=ColorRect.new();foe_token.color=Color("#9b5545");foe_token.size=Vector2(42,82);foe_token.position=Vector2(720,20);arena.add_child(foe_token)
	log=RichTextLabel.new();log.bbcode_enabled=true;log.scroll_following=true;log.size_flags_vertical=Control.SIZE_EXPAND_FILL;root.add_child(log)
	buttons=HBoxContainer.new();root.add_child(buttons)
	for item in [["Quick strike","strike"],["Guard","guard"],["Read and counter","read"],["Change weapon","swap"],["Retreat","retreat"]]:
		var b:=Button.new();b.text=item[0];b.pressed.connect(_act.bind(item[1]));buttons.add_child(b)
func _new_round()->void:
	round_number+=1;foe={"name":["Roadside Challenger","Escort Guard","Rebel Scout","Veteran Duelist","Sect Gatekeeper"][mini(round_number-1,4)],"tier":mini(1+int((int(fighter.get("wins",0))+1)/2),5),"stamina":100.0,"style":["Bajiquan","White Crane","Saber Guard"][random.randi_range(0,2)]};title_label.text="%s, Tier %d | %s | Crucible %d"%[fighter.get("name","Wayfarer"),fighter.get("tier",1),foe["name"],round_number];_log("%s enters. Opponent style: %s."%[foe["name"],foe["style"]]);_update_hud()
func _act(action:String)->void:
	if finished:return
	var stamina:Dictionary=fighter.get("stamina",{"arm":100.0,"core":100.0,"leg":100.0})
	match action:
		"strike":
			if float(stamina["leg"])<12:_log("Your root gives way; the strike misses.");stamina["leg"]=maxf(0,float(stamina["leg"])-8)
			elif random.randf()<0.6:
				var dealt:=random.randf_range(19,31)+float(fighter.get("tier",1))*2;foe["stamina"]=maxf(0,float(foe["stamina"])-dealt);stamina["leg"]=maxf(0,float(stamina["leg"])-7);stamina["core"]=maxf(0,float(stamina["core"])-4);_log("Your strike lands for %.0f footing damage."%dealt);_animate(player_token,1)
			else:_log("The opponent turns your attack aside.");stamina["arm"]=maxf(0,float(stamina["arm"])-5)
		"guard":stamina["arm"]=minf(100,float(stamina["arm"])+10);stamina["core"]=minf(100,float(stamina["core"])+4);_log("You settle behind a compact guard.")
		"read":
			stamina["core"]=maxf(0,float(stamina["core"])-5)
			if random.randf()<0.72:
				var counter:=random.randf_range(20,34);foe["stamina"]=maxf(0,float(foe["stamina"])-counter);_log("You read the telegraph and counter for %.0f damage."%counter)
			else:_log("The feint draws your attention; you lose breath.")
		"swap":
			if fighter.get("weapon")=="Guandao":fighter["weapon"]="Zhan Ma Dao";_log("You change to the shorter Zhan Ma Dao.")
			else:fighter["weapon"]="Guandao";_log("You ready the broad Guandao sweep.")
		"retreat":fighter["losses"]=int(fighter.get("losses",0))+1;_finish(false);return
	fighter["stamina"]=stamina
	if float(foe["stamina"])<=0:_finish(true);return
	var chance:=0.38+float(foe["tier"])*0.045-(0.12 if action=="read" else 0.0)
	if random.randf()<chance:
		_animate(foe_token,-1);var zone:=["arm","core","leg"][random.randi_range(0,2)];var incoming:=random.randf_range(8,15)+float(foe["tier"]);var factor:=0.45 if action=="guard" and zone=="arm" else 1.0;stamina[zone]=maxf(0,float(stamina[zone])-incoming*factor);if zone=="core":fighter["trauma"]=minf(1,float(fighter.get("trauma",0))+0.015);_log("The opponent strikes your %s."%zone)
	else:stamina["core"]=maxf(0,float(stamina["core"])-2);_log("The opponent misses and resets footing.")
	fighter["stamina"]=stamina
	if minf(float(stamina["arm"]),float(stamina["core"]),float(stamina["leg"]))<=0:_finish(false);return
	_update_hud()
func _finish(won:bool)->void:
	finished=true;for b in buttons.get_children():b.disabled=true
	if won:
		fighter["wins"]=int(fighter.get("wins",0))+1;fighter["experience"]=int(fighter.get("experience",0))+25;fighter["tier"]=mini(5,1+int(fighter["experience"]/100));_log("[color=gold]Victory. Experience and standing increase.[/color]")
		for k in ["arm","core","leg"]:fighter["stamina"][k]=minf(100,float(fighter["stamina"][k])+28)
		_check_moniker()
	else:fighter["losses"]=int(fighter.get("losses",0))+1;fighter["trauma"]=minf(1,float(fighter.get("trauma",0))+0.04);_log("[color=tomato]Defeat. Permanent internal trauma increases.[/color]")
	_save();var next:=Button.new();next.text="Next crucible" if won else "Return to creation";next.pressed.connect(_continue.bind(won));buttons.add_child(next);_update_hud()
func _continue(won:bool)->void:
	if not won:get_tree().change_scene_to_file(CREATOR);return
	finished=false;_new_round();for b in buttons.get_children():b.disabled=false
func _check_moniker()->void:
	var title:=""
	if fighter.get("style")=="Monkey-Style Footwork/Fist" and fighter.get("weapon")=="Iron-Shod Staff" and int(fighter["wins"])>=3:title="Victorious Fighting Buddha"
	if fighter.get("weapon")=="Three-Pointed Double-Edged Halberd" and float(fighter.get("sight_read",0))>=0.8 and int(fighter["wins"])>=3:title="Three-Pointed Sovereign"
	if not title.is_empty() and not title in fighter["monikers"]:fighter["monikers"].append(title);_log("[color=gold]Hidden moniker unlocked: %s[/color]"%title)
func _update_hud()->void:
	if bars.is_empty():return
	bars["foe"].value=float(foe.get("stamina",100));for k in ["arm","core","leg"]:bars[k].value=float(fighter.get("stamina",{}).get(k,100))
func _save()->void:
	var file:=FileAccess.open(SAVE_PATH,FileAccess.WRITE);if file:file.store_string(JSON.stringify(fighter))
func _log(line:String)->void:log.append_text(line+"\n")
func _animate(token:ColorRect,direction:float)->void:
	var start:=token.position.x;var tween:=create_tween();tween.tween_property(token,"position:x",start+direction*40,0.1);tween.tween_property(token,"position:x",start,0.16)
