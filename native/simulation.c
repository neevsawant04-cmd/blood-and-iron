#include "simulation.h"

static int32_t limit_value(int32_t value, int32_t low, int32_t high) {
    return value < low ? low : value > high ? high : value;
}
static uint32_t roll(BaiState *state) {
    uint32_t x = state->random_state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    state->random_state = x ? x : 1u;
    return state->random_state;
}
static void reset_round(BaiState *s) {
    s->player_arm = s->player_core = s->player_leg = 100;
    s->opponent_arm = s->opponent_core = s->opponent_leg = 100;
    s->turns = 0; s->status = 0;
}
void bai_start(BaiState *s, uint32_t seed) {
    if (!s) return;
    s->random_state = seed ? seed : 1u;
    s->round_number = 1; s->experience = 0; reset_round(s);
}
int32_t bai_step(BaiState *s, int32_t action) {
    int32_t *zones[3]; int32_t zone, damage, *opponent;
    if (!s || s->status != 0 || action < 0 || action > 3) return -1;
    if (action == 3) { s->status = 3; return 0; }
    if (action == 0 && (s->player_leg < 12 || s->player_core < 6)) return -2;
    ++s->turns;
    zones[0] = &s->player_arm; zones[1] = &s->player_core; zones[2] = &s->player_leg;
    if (action == 0) {
        s->player_leg = limit_value(s->player_leg - 6, 0, 100);
        s->player_core = limit_value(s->player_core - 4, 0, 100);
        if (roll(s) % 100 < 65) {
            zone = (int32_t)(roll(s) % 3);
            opponent = zone == 0 ? &s->opponent_arm : zone == 1 ? &s->opponent_core : &s->opponent_leg;
            *opponent = limit_value(*opponent - 18 - (int32_t)(roll(s) % 15), 0, 100);
        }
    } else if (action == 1) {
        s->player_arm = limit_value(s->player_arm + 12, 0, 100);
        s->player_core = limit_value(s->player_core + 5, 0, 100);
        s->player_leg = limit_value(s->player_leg + 5, 0, 100);
    } else {
        s->player_core = limit_value(s->player_core - 5, 0, 100);
        if (roll(s) % 100 < 75) {
            s->opponent_leg = limit_value(s->opponent_leg - 19 - (int32_t)(roll(s) % 12), 0, 100);
        }
    }
    if (s->opponent_arm == 0 || s->opponent_core == 0 || s->opponent_leg == 0) {
        s->status = 1; s->experience += 25; return 0;
    }
    if (roll(s) % 100 < (uint32_t)limit_value(40 + s->round_number * 2 - (action == 2 ? 12 : 0), 20, 80)) {
        zone = (int32_t)(roll(s) % 3); damage = 8 + (int32_t)(roll(s) % 10) + limit_value(s->round_number, 1, 8);
        if (action == 1 && zone == 0) damage /= 2;
        *zones[zone] = limit_value(*zones[zone] - damage, 0, 100);
    } else s->player_core = limit_value(s->player_core - 2, 0, 100);
    if (!s->player_arm || !s->player_core || !s->player_leg) s->status = 2;
    return 0;
}
int32_t bai_next_round(BaiState *s) {
    if (!s || s->status == 0) return -1;
    if (s->status == 1) ++s->round_number;
    reset_round(s); return 0;
}
int32_t bai_state_size(void) { return (int32_t)sizeof(BaiState); }

/* Shared by the CPU and OpenCL backends. A positive result means a win. */
static int32_t simulate_one(uint32_t seed, int32_t round_number) {
    BaiState s;
    bai_start(&s, seed);
    s.round_number = limit_value(round_number, 1, 100000);
    for (int32_t turn = 0; turn < 200 && s.status == 0; ++turn) {
        int32_t action = (s.player_core < 18 || s.player_leg < 20)
            ? 1 : (turn % 3 == 0 ? 2 : 0);
        if (bai_step(&s, action) < 0) break;
    }
    return s.status == 1 ? s.turns : -(s.turns ? s.turns : 1);
}

#ifndef __OPENCL_C_VERSION__
void bai_simulate_batch(uint32_t seed, int32_t round_number, int32_t count, int32_t *results) {
    if (!results || count <= 0) return;
    for (int32_t i = 0; i < count; ++i)
        results[i] = simulate_one(seed + (uint32_t)i * 2654435761u, round_number);
}
#endif
