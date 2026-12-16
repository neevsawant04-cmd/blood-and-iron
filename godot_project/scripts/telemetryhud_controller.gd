extends Control
var arm_guard_stamina:float=100
var core_breath_stamina:float=100
var leg_root_stamina:float=100
var internal_trauma:float=0
var active_moniker:String=""
func _ready()->void:
	var label:=Label.new();label.text="Arm guard | Core breath | Leg root | Internal trauma | Moniker";add_child(label)
