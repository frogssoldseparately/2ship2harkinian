#include "ActorBehavior.h"
#include "NpcSouls.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/CustomMessage/CustomMessage.h"
#include "2s2h/ShipInit.hpp"
#include "2s2h/ObjectExtension/ActorListIndex.h"

extern "C" {
#include "variables.h"
#include "functions.h"

#include "overlays/actors/ovl_En_Baba/z_en_baba.h"
#include "overlays/actors/ovl_En_Door/z_en_door.h"
#include "overlays/actors/ovl_En_Toto/z_en_toto.h"
#include "overlays/actors/ovl_Obj_Um/z_obj_um.h"
#include "overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.h"
#include "overlays/actors/ovl_En_Horse/z_en_horse.h"
}

#define CVAR_NAME "gEnhancements.Cutscenes.SkipStoryCutscenes"
#define CVAR CVarGetInteger(CVAR_NAME, 0)
// Used for actors that should only exist if a certain NPC exists.
#define PREVENT_RELATED_ACTOR_UPDATE(id, condition)                                      \
    COND_ID_HOOK(ShouldActorDraw, id, shouldRegister, [](Actor* actor, bool* should) {   \
        if (condition) {                                                                 \
            *should = false;                                                             \
            actor->shape.shadowDraw = nullptr;                                           \
        }                                                                                \
    });                                                                                  \
    COND_ID_HOOK(ShouldActorUpdate, id, shouldRegister, [](Actor* actor, bool* should) { \
        if (condition) {                                                                 \
            *should = false;                                                             \
            actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;                               \
        } else if (!actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) {                       \
            actor->flags |= ACTOR_FLAG_ATTENTION_ENABLED;                                \
        }                                                                                \
    });

// clang-format off
// This is a mapping of actors that should never initialize or update without their respective souls. Multiple actor
// ID's map to the same soul item as they are functionally the same character in-game.
std::unordered_map<int16_t, RandoItemId> npcSoulMap = {
    // Anju
    { ACTOR_EN_AN,           RI_SOUL_NPC_ANJU },
    // Anju's Grandmother
    { ACTOR_EN_NB,           RI_SOUL_NPC_ANJUS_GRANDMA },
    // Bankteller
    { ACTOR_EN_GINKO_MAN,    RI_SOUL_NPC_BANK_TELLER },
    // Bean Seller
    { ACTOR_EN_MS,           RI_SOUL_NPC_BEAN_SELLER },
    // Beaver Brothers
    { ACTOR_EN_AZ,           RI_SOUL_NPC_BEAVERS },
    // Bomb Shop Lady
    { ACTOR_EN_BABA,         RI_SOUL_NPC_BOMB_SHOP_LADY },
    // Jim and the Bombers
    { ACTOR_EN_BOMBERS,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMBERS2,     RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMA,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMB,      RI_SOUL_NPC_BOMBERS },
    // Butterflies
    { ACTOR_EN_BUTTE,        RI_SOUL_NPC_BUTTERFLIES },
    // Town and Milk Road Carpenters
    { ACTOR_EN_DAIKU,        RI_SOUL_NPC_CARPENTERS },
    { ACTOR_EN_DAIKU2,       RI_SOUL_NPC_CARPENTERS },
    { ACTOR_EN_MUTO,         RI_SOUL_NPC_CARPENTERS },
    // Cows
    { ACTOR_EN_COW,          RI_SOUL_NPC_COWS },
    // Cremia and Cremia's Cart
    { ACTOR_EN_MA_YTO,       RI_SOUL_NPC_CREMIA },
    { ACTOR_OBJ_UM,          RI_SOUL_NPC_CREMIA },
    // Cuccos and Chicks
    { ACTOR_EN_NIW,          RI_SOUL_NPC_CUCCOS },
    { ACTOR_EN_NWC,          RI_SOUL_NPC_CUCCOS },
    // Curiosity Shop Man
    { ACTOR_EN_FSN,          RI_SOUL_NPC_CURIOSITY_SHOP_MAN },
    // Dampe
    { ACTOR_EN_TK,           RI_SOUL_NPC_DAMPE },
    // Darmani's Ghost
    { ACTOR_EN_GG,           RI_SOUL_NPC_DARMANI },
    // Deku Butler
    { ACTOR_EN_DNO,          RI_SOUL_NPC_DEKU_BUTLER },
    // Deku King
    { ACTOR_EN_DNQ,          RI_SOUL_NPC_DEKU_KING },
    // Deku Princess
    { ACTOR_EN_DNP,          RI_SOUL_NPC_DEKU_PRINCESS },
    // Deku Guards
    { ACTOR_EN_HIDDEN_NUTS,  RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_DNS,          RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_LOOK_NUTS,    RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_GUARD_NUTS,   RI_SOUL_NPC_DEKUS },
    // Dogs
    { ACTOR_EN_RACEDOG,      RI_SOUL_NPC_DOGS },
    { ACTOR_EN_DG,           RI_SOUL_NPC_DOGS },
    // Evan
    { ACTOR_EN_ZOS,          RI_SOUL_NPC_EVAN },
    // Fisherman
    { ACTOR_EN_TSN,          RI_SOUL_NPC_FISHERMAN },
    // Flat and Sharp
    { ACTOR_EN_PO_COMPOSER,  RI_SOUL_NPC_FLAT_SHARP },
    // Frogs
    { ACTOR_EN_MINIFROG,     RI_SOUL_NPC_FROGS },
    // Gabora and Zubora
    { ACTOR_EN_KGY,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    { ACTOR_EN_KBT,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    // Gorman Brothers
    { ACTOR_EN_IN,           RI_SOUL_NPC_GORMAN_BROS },
    // Gorman
    { ACTOR_EN_GM,           RI_SOUL_NPC_GORMAN },
    // Goron Elder
    { ACTOR_EN_JG,           RI_SOUL_NPC_GORON_ELDER },
    // Goron Elder's Son
    { ACTOR_EN_GK,           RI_SOUL_NPC_GORON_ELDERS_SON },
    // Gorons - Medigoron, Don Gero Mask Goron, Racing Gorons, Generic Gorons
    { ACTOR_EN_GEG,          RI_SOUL_NPC_GORONS },
    { ACTOR_EN_S_GORO,       RI_SOUL_NPC_GORONS },
    { ACTOR_EN_IG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_RG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_GO,           RI_SOUL_NPC_GORONS },
    // Grog
    { ACTOR_EN_HS,           RI_SOUL_NPC_GROG },
    // Guru Guru
    { ACTOR_EN_GURUGURU,     RI_SOUL_NPC_GURU_GURU },
    // Honey and Darling
    { ACTOR_EN_FU,           RI_SOUL_NPC_HONEY_AND_DARLING },
    // Kaepora Gaebora
    { ACTOR_EN_OWL,          RI_SOUL_NPC_KAEPORA_GAEBORA },
    // Kafei
    { ACTOR_EN_TEST3,        RI_SOUL_NPC_KAFEI },
    // Kamaro
    { ACTOR_EN_YB,           RI_SOUL_NPC_KAMARO },
    // Keaton
    { ACTOR_EN_KITAN,        RI_SOUL_NPC_KEATON },
    // Kotake - Flying and Shop
    { ACTOR_EN_TRT,          RI_SOUL_NPC_KOTAKE },
    { ACTOR_EN_TRT2,         RI_SOUL_NPC_KOTAKE },
    // Koume - Flying and Tourist Hut
    { ACTOR_EN_DNH,          RI_SOUL_NPC_KOUME },
    { ACTOR_EN_TRU,          RI_SOUL_NPC_KOUME },
    // Lottery Shop Stall
    { ACTOR_EN_KUJIYA,       RI_SOUL_NPC_LOTTERY_SHOP_PERSON },
    // Lulu
    { ACTOR_EN_ZOV,          RI_SOUL_NPC_LULU },
    // Madame Aroma
    { ACTOR_EN_AL,           RI_SOUL_NPC_MADAME_AROMA },
    // Mamamu Yan
    { ACTOR_EN_AOB_01,       RI_SOUL_NPC_MAMAMU_YAN },
    // Marine Researcher
    { ACTOR_EN_MK,           RI_SOUL_NPC_MARINE_RESEARCHER },
    // Mayour Dotour
    { ACTOR_EN_DT,           RI_SOUL_NPC_MAYOR_DOTOUR },
    // Mikau
    { ACTOR_EN_ZOG,          RI_SOUL_NPC_MIKAU },
    // Monkeys
    { ACTOR_EN_MNK,          RI_SOUL_NPC_MONKEYS },
    // Mr Barten
    { ACTOR_EN_TAB,          RI_SOUL_NPC_MR_BARTEN },
    // Pamela and Pamela's Father
    { ACTOR_EN_HGO,          RI_SOUL_NPC_PAMELA_AND_FATHER },
    { ACTOR_EN_PAMERA,       RI_SOUL_NPC_PAMELA_AND_FATHER },
    // Pierre the Scarecrow
    { ACTOR_EN_KAKASI,       RI_SOUL_NPC_PIERRE },
    // Playground Scrubs
    { ACTOR_EN_LIFT_NUTS,    RI_SOUL_NPC_PLAYGROUND_SCRUB },
    // Postman - Moving and Counting Game
    { ACTOR_EN_PM,           RI_SOUL_NPC_POSTMAN },
    { ACTOR_EN_MM3,          RI_SOUL_NPC_POSTMAN },
    // Professor Shikashi
    { ACTOR_EN_BJI_01,       RI_SOUL_NPC_PROFESSOR_SHIKASHI },
    // Romani
    { ACTOR_EN_MA4,          RI_SOUL_NPC_ROMANI },
    { ACTOR_EN_MA_YTS,       RI_SOUL_NPC_ROMANI },
    // Rosa Sisters
    { ACTOR_EN_RZ,           RI_SOUL_NPC_ROSA_SISTERS },
    // Sakon
    { ACTOR_EN_SUTTARI,      RI_SOUL_NPC_SAKON },
    // Scrub Salesmen
    { ACTOR_EN_SCOPENUTS,    RI_SOUL_NPC_SCRUB_SALESMEN },
    { ACTOR_EN_AKINDONUTS,   RI_SOUL_NPC_SCRUB_SALESMEN },
    { ACTOR_EN_SELLNUTS,     RI_SOUL_NPC_SCRUB_SALESMEN },
    // Shiro
    { ACTOR_EN_STONE_HEISHI, RI_SOUL_NPC_SHIRO },
    // Shooting Gallery Guy - Town and Swamp
    { ACTOR_EN_SYATEKI_MAN,  RI_SOUL_NPC_SHOOTING_GALLERY_GUYS },
    // Shopkeepers - Trading Post, Bomb, Goron, and Zora
    { ACTOR_EN_SOB1,         RI_SOUL_NPC_SHOPKEEPERS },
    // Soldiers
    { ACTOR_EN_STOP_HEISHI,  RI_SOUL_NPC_SOLDIERS },
    { ACTOR_EN_HEISHI,       RI_SOUL_NPC_SOLDIERS },
    { ACTOR_EN_BAISEN,       RI_SOUL_NPC_SOLDIERS },
    // Spider House Men - Cursed Swamp and Ocean Spider House
    { ACTOR_EN_SSH,          RI_SOUL_NPC_SPIDER_HOUSE_MEN },
    { ACTOR_EN_STH,          RI_SOUL_NPC_SPIDER_HOUSE_MEN },
    // Spirit House Owner
    { ACTOR_EN_GB2,          RI_SOUL_NPC_SPIRIT_HOUSE_OWNER },
    // Swordsman
    { ACTOR_EN_KENDO_JS,     RI_SOUL_NPC_SWORDSMAN },
    // Talking Gibdos
    { ACTOR_EN_TALK_GIBUD,   RI_SOUL_NPC_TALKING_GIBDOS },
    // Tingle
    { ACTOR_EN_BAL,          RI_SOUL_NPC_TINGLE },
    // Toilet Hand
    { ACTOR_EN_BJT,          RI_SOUL_NPC_TOILET_HAND },
    // Toto
    { ACTOR_EN_TOTO,         RI_SOUL_NPC_TOTO },
    // Tourist Guide
    { ACTOR_EN_SHN,          RI_SOUL_NPC_TOURIST_GUIDE },
    // Townspeople - Mayor's Receptionist, Jugglers, Man in Tree, and Anju's Mother
    { ACTOR_EN_ANI,          RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_AH,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_JA,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_RECEPGIRL,    RI_SOUL_NPC_TOWNSPEOPLE },
    // Treasure Chest Shop Girl
    { ACTOR_EN_TAKARAYA,     RI_SOUL_NPC_TREASURE_CHEST_SHOP_GIRL },
    // Zoras - Pot Game, Lulu Fan, Stage Lights, and Band
    { ACTOR_EN_ZOT,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOB,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOD,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EFF_ZORABAND,    RI_SOUL_NPC_ZORAS },
};
// clang-format on

bool HaveNpcSoul(RandoItemId randoItemId) {
    if (randoItemId != RI_UNKNOWN) {
        return Flags_GetRandoInf(NPC_SOUL_RI_TO_RANDO_INF(randoItemId));
    }
    return true;
}

bool IsNpcSoulMissing(RandoItemId randoItemId) {
    return !HaveNpcSoul(randoItemId);
}

bool IsSpecialCaseActor(Actor* actor, RandoItemId randoItemId) {
    s16 sceneId = gPlayState->sceneId;

    switch (randoItemId) {
        case RI_SOUL_NPC_KAFEI:
            if (sceneId == SCENE_IKANA || sceneId == SCENE_SECOM) {
                // Prevent Kafei from waiting outside Sakon's hideout?
                return IsNpcSoulMissing(RI_SOUL_NPC_SAKON) || IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY) ||
                       IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
            } else if (sceneId == SCENE_ALLEY) {
                // Prevent Kafei from receiving a letter?
                return IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN) && CURRENT_DAY == 2 && CURRENT_TIME > CLOCK_TIME(15, 0);
            }
            break;
        case RI_SOUL_NPC_SAKON:
            if (sceneId == SCENE_AYASHIISHOP || sceneId == SCENE_TOWN) {
                // Prevent Sakon from selling the Bigger Bomb Bag?
                return IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) || IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY);
            } else if (sceneId == SCENE_BACKTOWN) {
                // Prevent Sakon from waiting on Bomb Shop Lady?
                return IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY);
            }
            break;
        case RI_SOUL_NPC_BOMB_SHOP_LADY:
            if (sceneId == SCENE_BACKTOWN) {
                // Prevent Bomb Shop Lady from walking in North Clock Town?
                return IsNpcSoulMissing(RI_SOUL_NPC_SAKON);
            }
            break;
        case RI_SOUL_NPC_POSTMAN:
            // JasonTODO: maybe postman should still try to deliver if the recipient doesn't exist?
            if (sceneId == SCENE_YADOYA) {
                // Prevent Postman from delivering Kafei's letter?
                return IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_ANJU);
            }
        case RI_SOUL_NPC_SHOPKEEPERS:
            if (sceneId == SCENE_8ITEMSHOP && CURRENT_TIME < CLOCK_TIME(21, 0)) {
                // Prevent Curiosity Shop Man from running daytime Trading Post?
                return IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
            }
    }

    return false;
}

RandoItemId GetNpcSoulItem(ActorId actorId) {
    auto it = npcSoulMap.find(actorId);
    if (it != npcSoulMap.end()) {
        return it->second;
    }
    return RI_UNKNOWN;
}

bool ShouldPreventNpcUpdate(Actor* actor, RandoItemId randoItemId) {
    return randoItemId != RI_UNKNOWN && (IsNpcSoulMissing(randoItemId) || IsSpecialCaseActor(actor, randoItemId));
}

bool ShouldPreventEnInvadepohInit(Actor* actor) {
    u8 type = EN_INVADEPOH_GET_TYPE(actor);
    switch (type) {
        case EN_INVADEPOH_TYPE_ROMANI_SILENT:
        case EN_INVADEPOH_TYPE_ROMANI_NIGHT_1:
        case EN_INVADEPOH_TYPE_ROMANI_BARN:
        case EN_INVADEPOH_TYPE_ROMANI_REWARD:
        case EN_INVADEPOH_TYPE_ROMANI_NIGHT_3:
            return IsNpcSoulMissing(RI_SOUL_NPC_ROMANI);
        case EN_INVADEPOH_TYPE_DOG:
            return IsNpcSoulMissing(RI_SOUL_NPC_DOGS);
        case EN_INVADEPOH_TYPE_CREMIA_NIGHT_3:
            return IsNpcSoulMissing(RI_SOUL_NPC_CREMIA);
    }
    return false;
}

bool ShouldPreventShopkeepersInit(Actor* actor) {
    s16 sceneId = gPlayState->sceneId;
    if (sceneId == SCENE_8ITEMSHOP && CURRENT_TIME < CLOCK_TIME(21, 0)) {
        return IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
    }
    return IsNpcSoulMissing(RI_SOUL_NPC_SHOPKEEPERS);
}

bool ShouldPreventDekuFlowerInit(Actor* actor) {
    s16 sceneId = gPlayState->sceneId;
    s16 actorListIndex = GetActorListIndex(actor);
    if (sceneId == SCENE_CLOCKTOWER ||
        (sceneId == SCENE_20SICHITAI || sceneId == SCENE_20SICHITAI2) && actorListIndex == 5 ||
        sceneId == SCENE_11GORONNOSATO || sceneId == SCENE_11GORONNOSATO2 || sceneId == SCENE_BANDROOM ||
        sceneId == SCENE_IKANA && actorListIndex == 2) {
        return IsNpcSoulMissing(RI_SOUL_NPC_SCRUB_SALESMEN);
    } else if (sceneId == SCENE_DEKUTES && (actorListIndex == 0 || actorListIndex == 1)) {
        return IsNpcSoulMissing(RI_SOUL_NPC_PLAYGROUND_SCRUB);
    }
    return false;
}

void Rando::ActorBehavior::InitNpcSoulsBehavior() {
    // JasonTODO: Individual actor stuff needs to be moved to the appropriate files
    bool shouldRegister = IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS];

    // Handle actor update suppression

    COND_HOOK(ShouldActorDraw, shouldRegister, [](Actor* actor, bool* should) {
        ActorId actorId = (ActorId)actor->id;
        RandoItemId randoItemId = GetNpcSoulItem(actorId);
        if (ShouldPreventNpcUpdate(actor, randoItemId)) {
            *should = false;
            actor->shape.shadowDraw = nullptr;
        }
    });

    COND_HOOK(ShouldActorUpdate, shouldRegister, [](Actor* actor, bool* should) {
        ActorId actorId = (ActorId)actor->id;
        RandoItemId randoItemId = GetNpcSoulItem(actorId);

        if (randoItemId != RC_UNKNOWN) {
            if (ShouldPreventNpcUpdate(actor, randoItemId)) {
                *should = false;
                actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            } else if (!actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) {
                actor->flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            }
        }
    });

    // Cremia's donkeys shouldn't update if Cremia's soul isn't owned.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_HORSE, gPlayState->sceneId == SCENE_F01 && ENHORSE_IS_DONKEY_TYPE(actor) &&
                                                     IsNpcSoulMissing(RI_SOUL_NPC_CREMIA));

    // Prevent Alien types that take on the appearance of NPC's if the respective soul isn't owned.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_INVADEPOH, ShouldPreventEnInvadepohInit(actor));

    // JasonTODO: split shopkeepers up into their own souls
    // Shopkeepers are special.
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_OSSAN, ShouldPreventShopkeepersInit(actor));

    // Bombers Balloon
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_EN_BOMBAL, IsNpcSoulMissing(RI_SOUL_NPC_BOMBERS));

    // Large Scrub Flowers
    PREVENT_RELATED_ACTOR_UPDATE(ACTOR_OBJ_ETCETERA, ShouldPreventDekuFlowerInit(actor));

    // JasonTODO: prevent Romani's/Cremia's dialogues in Barn/House when souls aren't owned
    // JasonTODO: handle Madame Aroma/Gorman/Toto conversation in Mayor's Residence

    // Miscellaneous changes to accompany the presence/absense of various NPC's.

    // Flat's Tomb relies on having the Flat and Sharp soul. The tomb is made targetable by an action function, so
    // supressing updates is all that's needed here.
    COND_ID_HOOK(ShouldActorUpdate, ACTOR_BG_HAKA_TOMB, shouldRegister, [](Actor* actor, bool* should) {
        if (IsNpcSoulMissing(RI_SOUL_NPC_FLAT_SHARP)) {
            *should = false;
        }
    });

    // Some doors should be manually locked if certain NPC souls are not owned. Adopting Dampe's door schedule keeps it
    // perpetually locked.
    COND_ID_HOOK(OnActorInit, ACTOR_EN_DOOR, shouldRegister, [](Actor* actor) {
        EnDoor* enDoor = (EnDoor*)actor;
        s16 sceneId = gPlayState->sceneId;

        if (sceneId == SCENE_33ZORACITY) {
            if (DOOR_GET_TRANSITION_ID(actor) < 4 && IsNpcSoulMissing(RI_SOUL_NPC_ZORAS)) {
                // << JasonTODO: this might be unnecessary
                actor->params &= ~0x3FF;
                actor->params |= (ENDOOR_TYPE_SCHEDULE << 7) | ENDOOR_SCH_TYPE_DAMPES_HOUSE;
                // >>
                enDoor->doorType = ENDOOR_TYPE_SCHEDULE;
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_DAMPES_HOUSE;
            }
        } else if (sceneId == SCENE_ALLEY) {
            if (CURRENT_DAY == 2 && (IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN)) ||
                CURRENT_DAY == 3 &&
                    (IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) || IsNpcSoulMissing(RI_SOUL_NPC_SAKON) ||
                     IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY))) {
                // << JasonTODO: this might be unnecessary
                actor->params &= ~0x7F;
                actor->params |= ENDOOR_SCH_TYPE_DAMPES_HOUSE;
                // >>
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_DAMPES_HOUSE;
            }
        }
    });

    // Manually locked doors need to be manually unlocked.
    COND_ID_HOOK(OnActorUpdate, ACTOR_EN_DOOR, shouldRegister, [](Actor* actor) {
        EnDoor* enDoor = (EnDoor*)actor;
        EnDoorType doorType = (EnDoorType)ENDOOR_GET_TYPE(actor);
        s16 sceneId = gPlayState->sceneId;

        if (sceneId == SCENE_33ZORACITY) {
            if (DOOR_GET_TRANSITION_ID(actor) < 4 && doorType == ENDOOR_TYPE_SCHEDULE &&
                !IsNpcSoulMissing(RI_SOUL_NPC_ZORAS)) {
                // << JasonTODO: this might be unnecessary
                actor->params &= ~0x3FF;
                actor->params |= (ENDOOR_TYPE_WHOLE_DAY << 7) | 0x7F;
                // >>
                enDoor->doorType = ENDOOR_TYPE_WHOLE_DAY;
                enDoor->typeVar.halfDayCheck = 0x7f;
            }
        } else if (sceneId == SCENE_ALLEY) {
            EnDoorScheduleType scheduleType = (EnDoorScheduleType)ENDOOR_GET_TYPE_VAR(actor);
            if (scheduleType != ENDOOR_SCH_TYPE_LAUNDRY_POOL &&
                (CURRENT_DAY == 2 && !IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) && !IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN) ||
                 CURRENT_DAY == 3 && !IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) &&
                     !IsNpcSoulMissing(RI_SOUL_NPC_SAKON) && !IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY))) {
                // << JasonTODO: this might be unnecessary
                actor->params &= ~0x7F;
                actor->params |= ENDOOR_SCH_TYPE_LAUNDRY_POOL;
                // >>
                enDoor->typeVar.schType = ENDOOR_SCH_TYPE_LAUNDRY_POOL;
            }
        }
    });

    COND_ID_HOOK(OnActorEntryHalfDaysBits, ACTOR_OBJ_HUGEBOMBIWA, shouldRegister,
                 [](ActorEntry* entry, s32* halfDayBits) {
                     // The Milk Road boulder shouldn't be broken if a carpenter doesn't exist to break it.
                     if (gPlayState->sceneId == SCENE_ROMANYMAE && IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS)) {
                         *halfDayBits = HALFDAYBIT_ALL;
                     }
                 });

    COND_VB_SHOULD(VB_MSG_SCRIPT_CHECK_ITEM, shouldRegister, {
        Actor* actor = va_arg(args, Actor*);
        u16 item = va_arg(args, u16);

        // The postman can't deliver the letter if Madame Aroma doesn't exist.
        if (actor->id == ACTOR_EN_PM && item == ITEM_LETTER_MAMA) {
            *should = !IsNpcSoulMissing(RI_SOUL_NPC_MADAME_AROMA);
        }
    });

    COND_VB_SHOULD(VB_EN_FSN_HAS_BIGGER_BOMB_BAG, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY) && !IsNpcSoulMissing(RI_SOUL_NPC_SAKON)) {
            *should = false;
        }
    });

    COND_VB_SHOULD(VB_EN_SOB1_HAS_BIGGER_BOMB_BAG, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_SAKON) && !IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY)) {
            // It's after the time Bomb Shop Lady walks through North Clock Town
            *should = CURRENT_DAY > 1 || CURRENT_TIME > CLOCK_TIME(0, 30);
        }
    });

    COND_VB_SHOULD(VB_START_CUTSCENE, shouldRegister, {
        s16* csId = va_arg(args, s16*);
        Actor* actor = va_arg(args, Actor*);

        if (gPlayState->sceneId == SCENE_MILK_BAR && *csId == 14 && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN)) {
            *should = false;
            // "Bravo!!! ..."
            Message_StartTextbox(gPlayState, 0x2B34, actor);
        }
    });

    COND_VB_SHOULD(VB_SET_WINDFISH_FLAGS, shouldRegister, { *should = !IsNpcSoulMissing(RI_SOUL_NPC_GORMAN); });

    // Some flags need to be set. If you go to milk road after, it pulls you into the cutscene
    COND_VB_SHOULD(VB_FULL_CREMIA_ESCORT, shouldRegister, {
        ObjUm* objUm = va_arg(args, ObjUm*);
        if (IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            *should = false;
            CutsceneManager_Stop(objUm->dyna.actor.csId);
            Audio_SetCutsceneFlag(false);
            SET_WEEKEVENTREG(WEEKEVENTREG_59_02);
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            gSaveContext.nextCutsceneIndex = 0;
            gPlayState->nextEntrance = ENTRANCE(TERMINA_FIELD, 13);
            gPlayState->transitionType = TRANS_TYPE_64;
            gSaveContext.nextTransitionType = TRANS_TYPE_FADE_WHITE;
            gPlayState->transitionTrigger = TRANS_TRIGGER_START;
            gSaveContext.save.time += CLOCK_TIME(1, 0) + 2;
        }
    });

    COND_VB_SHOULD(VB_PREVENT_SETUP_MIDNIGHT_MEETING, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN)) {
            *should = true;
        }
    });

    COND_VB_SHOULD(VB_GIVE_ESCORT_REWARD, shouldRegister, { *should = !IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS); });

    COND_ID_HOOK(OnSceneInit, SCENE_00KEIKOKU, shouldRegister, [](s8 sceneId, s8 spawnNum) {
        if (spawnNum == 13 && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            CustomMessage::StartTextbox("You had an uneventful ride back to town.", { .textboxType = 2 });
        }
    });

    COND_VB_SHOULD(VB_REACT_TO_COUPLES_MASK, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS) || IsNpcSoulMissing(RI_SOUL_NPC_SOLDIERS)) {
            *should = false;
        }
    });

    // Prevent Gorman Bros' gates from moving after warding off the aliens.
    COND_VB_SHOULD(VB_MOVE_GORMAN_GATES, shouldRegister, {
        if (IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            *should = false;
        }
    });
}

void RegisterAltSkipMilkCutscenes() {
    COND_VB_SHOULD(VB_PLAY_TRANSITION_CS, CVAR && IS_RANDO, {
        if (gSaveContext.save.cutsceneIndex == 0x0 && gSaveContext.save.entrance == ENTRANCE(ROMANI_RANCH, 11) &&
            RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS] == RO_GENERIC_ON && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            gSaveContext.save.cutsceneIndex = 0;
            gSaveContext.save.entrance = ENTRANCE(TERMINA_FIELD, 13);
            SET_WEEKEVENTREG(WEEKEVENTREG_59_02);
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            // JasonTODO: set the proper amount of elapsed time
            gSaveContext.save.time += CLOCK_TIME(1, 0) + 2 + 0x50a;
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterAltSkipMilkCutscenes, { CVAR_NAME, "IS_RANDO" });