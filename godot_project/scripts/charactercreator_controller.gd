extends Control
const SAVE_PATH := "user://fighter.json"
const ARENA_SCENE := "res://scenes/Arena25D.tscn"
var name_input: LineEdit
var face_select: OptionButton
var gender_select: OptionButton
var weapon_select: OptionButton
var style_select: OptionButton
var message: Label
func _ready() -> void:
	var bg:=ColorRect.new();bg.color=Color("#171a1b");bg.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(bg)
	var margin:=MarginContainer.new();margin.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);margin.add_theme_constant_override("margin_left",48);margin.add_theme_constant_override("margin_top",36);margin.add_theme_constant_override("margin_right",48);margin.add_theme_constant_override("margin_bottom",36);add_child(margin)
	var panel:=VBoxContainer.new();panel.add_theme_constant_override("separation",12);margin.add_child(panel)
	var title:=Label.new();title.text="BLOOD & IRON";title.add_theme_font_size_override("font_size",38);panel.add_child(title)
	var subtitle:=Label.new();subtitle.text="Create a fighter. Earn a name in the crucible.";panel.add_child(subtitle)
	name_input=LineEdit.new();name_input.text="Wayfarer";name_input.placeholder_text="Fighter name";panel.add_child(name_input)
	face_select=OptionButton.new();for id in ["northern_square_jaw","central_scholar_brow","western_sharp_cheekbone","southern_lean_bridge","gobi_wind_weathered","eastern_soft_profile","riverlands_broad_cheek","coastal_narrow_face","highland_steady_gaze","southern_delta_round"]:face_select.add_item(id);panel.add_child(_row("Face template",face_select))
	gender_select=OptionButton.new();gender_select.add_item("Male");gender_select.add_item("Female");panel.add_child(_row("Gender",gender_select))
	style_select=OptionButton.new();for s in ["Bajiquan","Fujian White Crane","Monkey-Style Footwork/Fist","Foshan Hung Ga"]:style_select.add_item(s);panel.add_child(_row("Starting style",style_select))
	weapon_select=OptionButton.new();for w in ["Guandao","Zhan Ma Dao","Iron-Shod Staff","Wudang Straight Sword"]:weapon_select.add_item(w);panel.add_child(_row("Starting weapon",weapon_select))
	var begin:=Button.new();begin.text="Enter the courtyard";begin.pressed.connect(_begin);panel.add_child(begin)
	message=Label.new();panel.add_child(message)
func _row(label_text:String,control:Control)->Control:
	var row:=HBoxContainer.new();var label:=Label.new();label.text=label_text;label.custom_minimum_size.x=180;row.add_child(label);row.add_child(control);return row
func _begin()->void:
	var profile={"name":name_input.text.strip_edges(),"gender":gender_select.get_item_text(gender_select.selected),"face_template":face_select.get_item_text(face_select.selected),"style":style_select.get_item_text(style_select.selected),"weapon":weapon_select.get_item_text(weapon_select.selected),"age":22,"tier":1,"experience":0,"wins":0,"losses":0,"monikers":[],"sight_read":0.55,"stamina":{"arm":100.0,"core":100.0,"leg":100.0},"trauma":0.0}
	if str(profile["name"]).is_empty():profile["name"]="Wayfarer"
	var f:=FileAccess.open(SAVE_PATH,FileAccess.WRITE);if f==null:message.text="Could not create save file.";return
	f.store_string(JSON.stringify(profile));get_tree().change_scene_to_file(ARENA_SCENE)
