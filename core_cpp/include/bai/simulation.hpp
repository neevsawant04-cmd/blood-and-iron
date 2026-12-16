#pragma once
#include "bai/types.hpp"
namespace bai {
StrikeResult resolve_strike(const Fighter&,const Arena&,float weapon_length_m,float swing_arc_deg,const std::string& target_zone,const std::string& armor);
bool valid_sect_entry(const std::string& sect,const std::string& school,Gender gender); float footwork_modifier(const Fighter&,const Arena&); std::string npc_response(const Fighter&,bool outmatched); std::vector<std::string> evaluate_monikers(const Fighter&); float stamina_recovery_cap(const Fighter&,Zone); float breathing_recovery_multiplier(int active_method_count); float style_collision_reflex_lag(int unrelated_active_style_count); bool elder_stage_unlocked(const Fighter&); float elder_speed_multiplier(const Fighter&); float armor_heat_weight_tax(const std::string& armor);
}
