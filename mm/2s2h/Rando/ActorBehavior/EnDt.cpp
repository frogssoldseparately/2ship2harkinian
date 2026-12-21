#include "ActorBehavior.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "Rando/ActorBehavior/NpcSouls.h"

extern "C" {}

void Rando::ActorBehavior::InitEnDtBehavior() {
    COND_VB_SHOULD(VB_REACT_TO_COUPLES_MASK, IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS], {
        if (IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS) || IsNpcSoulMissing(RI_SOUL_NPC_SOLDIERS)) {
            *should = false;
        }
    });
}