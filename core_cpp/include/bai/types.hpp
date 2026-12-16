#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace bai {
enum class Gender { Male, Female }; enum class LifeStage { Youth, Prime, Veteran, Sunset }; enum class Zone : std::uint8_t { Arm, Core, Leg, Head, Count };
struct FaceProfile { std::string template_id; int brow_id{},eye_id{},nose_id{},jaw_id{},hair_id{},beard_id{},skin_tone_id{}; float age_wrinkle_level{}; std::vector<std::string> facial_scar_ids; };
struct Fighter { std::string id,background,primary_style,weapon,sect; Gender gender{Gender::Male}; LifeStage life_stage{LifeStage::Prime}; int age{25}; float bone_frame{0.5f},comprehension{0.5f},sight_read{0.5f},composure{0.5f},structural_power{0.5f}; std::array<float,3> stamina{100,100,100},max_stamina{100,100,100}; std::array<float,4> internal_trauma{}; FaceProfile face; bool mounted{},retreated{},cornered{}; int crucible_wins{},outlaw_leaders_defeated{},disarms{},wall_clang_errors{},heavy_strikes_absorbed{}; bool nonlethal_wins{},outnumbered_victory{}; std::string armor{"CivilianCloth"}; std::vector<std::string> mastered_styles,monikers; };
struct Arena { std::string name; float width_m{5},ceiling_m{3},floor_friction{0.8f}; bool bamboo_gorge{}; }; struct StrikeResult { bool hit{},wall_clang{},seam_hit{}; float blunt_transfer{}; };
}
