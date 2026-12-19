#ifndef BLOOD_AND_IRON_SIMULATION_H
#define BLOOD_AND_IRON_SIMULATION_H
#if defined(__OPENCL_C_VERSION__)
typedef uint uint32_t;
typedef int int32_t;
#define BAI_EXPORT
#else
#include <stdint.h>
#if defined(_WIN32)
#define BAI_EXPORT __declspec(dllexport)
#else
#define BAI_EXPORT __attribute__((visibility("default")))
#endif
#endif
typedef struct {
    uint32_t random_state;
    int32_t player_arm, player_core, player_leg;
    int32_t opponent_arm, opponent_core, opponent_leg;
    int32_t round_number, experience, turns, status;
} BaiState;
/* Actions: strike, guard, focus, retreat. Status: active, won, lost, retreated. */
BAI_EXPORT void bai_start(BaiState *state, uint32_t seed);
BAI_EXPORT int32_t bai_step(BaiState *state, int32_t action);
BAI_EXPORT int32_t bai_next_round(BaiState *state);
BAI_EXPORT int32_t bai_state_size(void);
#ifndef __OPENCL_C_VERSION__
BAI_EXPORT void bai_simulate_batch(uint32_t seed, int32_t round_number, int32_t count, int32_t *results);
#endif
#endif
