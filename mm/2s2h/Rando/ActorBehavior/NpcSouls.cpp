#include "ActorBehavior.h"
#include "NpcSouls.h"
#include <libultraship/bridge/consolevariablebridge.h>
#include "2s2h/CustomMessage/CustomMessage.h"
#include "2s2h/ShipInit.hpp"

extern "C" {
#include "variables.h"
#include "functions.h"

#include "overlays/actors/ovl_En_Baba/z_en_baba.h"
#include "overlays/actors/ovl_En_Door/z_en_door.h"
#include "overlays/actors/ovl_En_Toto/z_en_toto.h"
#include "overlays/actors/ovl_Obj_Um/z_obj_um.h"
}

#define CVAR_NAME "gEnhancements.Cutscenes.SkipStoryCutscenes"
#define CVAR CVarGetInteger(CVAR_NAME, 0)

// clang-format off
std::unordered_map<int16_t, RandoItemId> npcSoulMap = {
    { ACTOR_EN_AN,           RI_SOUL_NPC_ANJU },
    { ACTOR_EN_NB,           RI_SOUL_NPC_ANJUS_GRANDMA },
    { ACTOR_EN_GINKO_MAN,    RI_SOUL_NPC_BANK_TELLER },
    { ACTOR_EN_MS,           RI_SOUL_NPC_BEAN_SELLER },
    { ACTOR_EN_AZ,           RI_SOUL_NPC_BEAVERS },
    { ACTOR_EN_DAI,          RI_SOUL_NPC_BIGGORON },
    { ACTOR_EN_BABA,         RI_SOUL_NPC_BOMB_SHOP_LADY },
    { ACTOR_EN_BOMBERS,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMBERS2,     RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMA,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BOMJIMB,      RI_SOUL_NPC_BOMBERS },
    { ACTOR_EN_BUTTE,        RI_SOUL_NPC_BUTTERFLIES },
    { ACTOR_EN_DAIKU,        RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_DAIKU2,       RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_MUTO,         RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_STOP_HEISHI,  RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_HEISHI,       RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_BAISEN,       RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS },
    { ACTOR_EN_COW,          RI_SOUL_NPC_COWS },
    { ACTOR_EN_MA_YTO,       RI_SOUL_NPC_CREMIA },
    { ACTOR_EN_NIW,          RI_SOUL_NPC_CUCCOS },
    { ACTOR_EN_NWC,          RI_SOUL_NPC_CUCCOS },
    { ACTOR_EN_FSN,          RI_SOUL_NPC_CURIOSITY_SHOP_MAN },
    { ACTOR_EN_OSSAN,        RI_SOUL_NPC_CURIOSITY_SHOP_MAN },
    { ACTOR_EN_TK,           RI_SOUL_NPC_DAMPE },
    { ACTOR_EN_GG,           RI_SOUL_NPC_DARMANI },
    { ACTOR_EN_DNO,          RI_SOUL_NPC_DEKU_BUTLER },
    { ACTOR_EN_DNQ,          RI_SOUL_NPC_DEKU_KING },
    { ACTOR_EN_DNP,          RI_SOUL_NPC_DEKU_PRINCESS },
    { ACTOR_EN_HIDDEN_NUTS,  RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_DNS,          RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_LOOK_NUTS,    RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_GUARD_NUTS,   RI_SOUL_NPC_DEKUS },
    { ACTOR_EN_RACEDOG,      RI_SOUL_NPC_DOGS },
    { ACTOR_EN_DG,           RI_SOUL_NPC_DOGS },
    { ACTOR_EN_TSN,          RI_SOUL_NPC_FISHERMAN },
    { ACTOR_EN_PO_COMPOSER,  RI_SOUL_NPC_FLAT_SHARP },
    { ACTOR_EN_MINIFROG,     RI_SOUL_NPC_FROGS },
    { ACTOR_EN_KGY,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    { ACTOR_EN_KBT,          RI_SOUL_NPC_GABORA_AND_ZUBORA },
    { ACTOR_EN_IN,           RI_SOUL_NPC_GORMAN_BROS },
    { ACTOR_EN_GM,           RI_SOUL_NPC_GORMAN },
    { ACTOR_EN_JG,           RI_SOUL_NPC_GORON_ELDER },
    { ACTOR_EN_GK,           RI_SOUL_NPC_GORON_ELDERS_SON },
    { ACTOR_EN_GEG,          RI_SOUL_NPC_GORONS },
    { ACTOR_EN_S_GORO,       RI_SOUL_NPC_GORONS },
    { ACTOR_EN_IG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_RG,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_GO,           RI_SOUL_NPC_GORONS },
    { ACTOR_EN_HS,           RI_SOUL_NPC_GROG },
    { ACTOR_EN_GURUGURU,     RI_SOUL_NPC_GURU_GURU },
    { ACTOR_EN_FU,           RI_SOUL_NPC_HONEY_AND_DARLING },
    { ACTOR_EN_OWL,          RI_SOUL_NPC_KAEPORA_GAEBORA },
    { ACTOR_EN_TEST3,        RI_SOUL_NPC_KAFEI },
    { ACTOR_EN_YB,           RI_SOUL_NPC_KAMARO },
    { ACTOR_EN_KITAN,        RI_SOUL_NPC_KEATON },
    { ACTOR_EN_TRT,          RI_SOUL_NPC_KOTAKE },
    { ACTOR_EN_TRT2,         RI_SOUL_NPC_KOTAKE },
    { ACTOR_EN_DNH,          RI_SOUL_NPC_KOUME },
    { ACTOR_EN_TRU,          RI_SOUL_NPC_KOUME },
    { ACTOR_EN_KUJIYA,       RI_SOUL_NPC_LOTTERY_SHOP_PERSON },
    { ACTOR_EN_AL,           RI_SOUL_NPC_MADAME_AROMA },
    { ACTOR_EN_AOB_01,       RI_SOUL_NPC_MAMAMU_YAN },
    { ACTOR_EN_MK,           RI_SOUL_NPC_MARINE_RESEARCHER },
    { ACTOR_EN_DT,           RI_SOUL_NPC_MAYOR_DOTOUR },
    { ACTOR_EN_ZOG,          RI_SOUL_NPC_MIKAU },
    { ACTOR_EN_MNK,          RI_SOUL_NPC_MONKEYS },
    { ACTOR_EN_TAB,          RI_SOUL_NPC_MR_BARTEN },
    { ACTOR_EN_SSH,          RI_SOUL_NPC_SPIDER_HOUSE_MEN },
    { ACTOR_EN_STH,          RI_SOUL_NPC_SPIDER_HOUSE_MEN },
    { ACTOR_EN_HGO,          RI_SOUL_NPC_PAMELA_AND_FATHER },
    { ACTOR_EN_PAMERA,       RI_SOUL_NPC_PAMELA_AND_FATHER },
    { ACTOR_EN_KAKASI,       RI_SOUL_NPC_PIERRE },
    { ACTOR_EN_LIFT_NUTS,    RI_SOUL_NPC_PLAYGROUND_SCRUB },
    { ACTOR_EN_PM,           RI_SOUL_NPC_POSTMAN },
    { ACTOR_EN_MM3,          RI_SOUL_NPC_POSTMAN },
    { ACTOR_EN_BJI_01,       RI_SOUL_NPC_PROFESSOR_SHIKASHI },
    { ACTOR_EN_MA4,          RI_SOUL_NPC_ROMANI },
    { ACTOR_EN_MA_YTS,       RI_SOUL_NPC_ROMANI },
    { ACTOR_EN_RZ,           RI_SOUL_NPC_ROSA_SISTERS },
    { ACTOR_EN_SUTTARI,      RI_SOUL_NPC_SAKON },
    { ACTOR_EN_SCOPENUTS,    RI_SOUL_NPC_SCRUB_SALESMEN },
    { ACTOR_EN_AKINDONUTS,   RI_SOUL_NPC_SCRUB_SALESMEN },
    { ACTOR_EN_SELLNUTS,     RI_SOUL_NPC_SCRUB_SALESMEN },
    { ACTOR_EN_STONE_HEISHI, RI_SOUL_NPC_SHIRO },
    { ACTOR_EN_SYATEKI_MAN,  RI_SOUL_NPC_SHOOTING_GALLERY_GUYS },
    { ACTOR_EN_SOB1,         RI_SOUL_NPC_SHOPKEEPERS },
    { ACTOR_EN_GB2,          RI_SOUL_NPC_SPIRIT_HOUSE_OWNER },
    { ACTOR_EN_KENDO_JS,     RI_SOUL_NPC_SWORDSMAN },
    { ACTOR_EN_TALK_GIBUD,   RI_SOUL_NPC_TALKING_GIBDOS },
    { ACTOR_EN_BAL,          RI_SOUL_NPC_TINGLE },
    { ACTOR_EN_BJT,          RI_SOUL_NPC_TOILET_HAND },
    { ACTOR_EN_TOTO,         RI_SOUL_NPC_TOTO },
    { ACTOR_EN_SHN,          RI_SOUL_NPC_TOURIST_GUIDE },
    { ACTOR_EN_ANI,          RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_AH,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_JA,           RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_RECEPGIRL,    RI_SOUL_NPC_TOWNSPEOPLE },
    { ACTOR_EN_TAKARAYA,     RI_SOUL_NPC_TREASURE_CHEST_SHOP_GIRL },
    { ACTOR_EN_ZOV,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOT,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOB,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOD,          RI_SOUL_NPC_ZORAS },
    { ACTOR_EN_ZOS,          RI_SOUL_NPC_ZORAS },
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

bool IsSpecialCase(RandoItemId randoItemId) {
    if (randoItemId == RI_UNKNOWN) {
        return false;
    }

    s16 sceneId = gPlayState->sceneId;

    switch (randoItemId) {
        case RI_SOUL_NPC_KAFEI:
            if (sceneId == SCENE_IKANA || sceneId == SCENE_SECOM) {
                // Prevent Kafei from waiting outside Sakon's hideout?
                return IsNpcSoulMissing(RI_SOUL_NPC_SAKON) || IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY) ||
                       IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN);
            } else if (sceneId == SCENE_ALLEY) {
                // Prevent Kafei from receiving a letter?
                return IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN) && CURRENT_DAY == 2 && CURRENT_TIME > CLOCK_TIME(15, 00);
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
            if (sceneId == SCENE_YADOYA) {
                // Prevent Postman from delivering Kafei's letter?
                return IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_ANJU);
            }
    }

    return false;
}

RandoItemId GetNpcSoulItem(ActorId npcId) {
    auto it = npcSoulMap.find(npcId);
    if (it != npcSoulMap.end()) {
        return it->second;
    }
    return RI_UNKNOWN;
}

void PreventBalladFlags(FlagType flagType, u32 flag) {
}

void Rando::ActorBehavior::InitNpcSoulsBehavior() {
    bool shouldRegister = IS_RANDO && RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS];

    // Due to there being no checks in the main hall without zoras, there's no way to get Zoras soul after these doors
    // are initialized and thus no need to recheck without another init.
    COND_ID_HOOK(OnActorInit, ACTOR_EN_DOOR, shouldRegister, [](Actor* actor) {
        EnDoor* enDoor = (EnDoor*)actor;
        s32 params = actor->params;
        // All Zora Hall doors except the shop door
        if (gPlayState->sceneId == SCENE_33ZORACITY && (params >> 10) < 4 && IsNpcSoulMissing(RI_SOUL_NPC_ZORAS)) {
            // Persistently locked with a fitting vanilla message.
            actor->params |= (ENDOOR_TYPE_SCHEDULE << 7);
            enDoor->doorType = ENDOOR_TYPE_SCHEDULE;
            enDoor->typeVar.schType = ENDOOR_SCH_TYPE_DAMPES_HOUSE;
        }
    });

    COND_ID_HOOK(
        OnActorEntryHalfDaysBits, ACTOR_OBJ_HUGEBOMBIWA, shouldRegister, [](ActorEntry* entry, s32* halfDayBits) {
            if (gPlayState->sceneId == SCENE_ROMANYMAE && IsNpcSoulMissing(RI_SOUL_NPC_CARPENTERS_AND_SOLDIERS)) {
                *halfDayBits = HALFDAYBIT_ALL;
            }
        });

    COND_HOOK(ShouldActorDraw, shouldRegister, [](Actor* actor, bool* should) {
        RandoItemId randoItemId = GetNpcSoulItem((ActorId)actor->id);
        if (IsNpcSoulMissing(randoItemId) || IsSpecialCase(randoItemId)) {
            *should = false;
            actor->shape.shadowDraw = nullptr;
        }
    });

    COND_HOOK(ShouldActorUpdate, shouldRegister, [](Actor* actor, bool* should) {
        RandoItemId randoItemId = GetNpcSoulItem((ActorId)actor->id);
        if (randoItemId != RI_UNKNOWN) {
            if (IsNpcSoulMissing(randoItemId) || IsSpecialCase(randoItemId)) {
                *should = false;
                actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            } else if (!actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) {
                actor->flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            }
        }
    });

    COND_VB_SHOULD(VB_DOOR_IS_LOCKED, shouldRegister, {
        EnDoor* enDoor = va_arg(args, EnDoor*);
        ScheduleOutput* scheduleOutput = va_arg(args, ScheduleOutput*);
        // Laundry Pool door stays locked when certain souls aren't acquired.
        if (gPlayState->sceneId == SCENE_ALLEY &&
            (CURRENT_DAY == 2 && (IsNpcSoulMissing(RI_SOUL_NPC_KAFEI) || IsNpcSoulMissing(RI_SOUL_NPC_POSTMAN)) ||
             CURRENT_DAY == 3 &&
                 (IsNpcSoulMissing(RI_SOUL_NPC_CURIOSITY_SHOP_MAN) || IsNpcSoulMissing(RI_SOUL_NPC_SAKON) ||
                  IsNpcSoulMissing(RI_SOUL_NPC_BOMB_SHOP_LADY)))) {
            *should = true;
            // Show locked door text.
            scheduleOutput->result = 12;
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
}

void RegisterAltSkipMilkCutscenes() {
    COND_VB_SHOULD(VB_PLAY_TRANSITION_CS, CVAR && IS_RANDO, {
        if (gSaveContext.save.cutsceneIndex == 0x0 && gSaveContext.save.entrance == ENTRANCE(ROMANI_RANCH, 11) &&
            RANDO_SAVE_OPTIONS[RO_SHUFFLE_NPC_SOULS] == RO_GENERIC_ON && IsNpcSoulMissing(RI_SOUL_NPC_GORMAN_BROS)) {
            gSaveContext.save.cutsceneIndex = 0;
            gSaveContext.save.entrance = ENTRANCE(TERMINA_FIELD, 13);
            SET_WEEKEVENTREG(WEEKEVENTREG_59_02);
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            // TODO: set the proper amount of elapsed time
            gSaveContext.save.time += CLOCK_TIME(1, 0) + 2 + 0x50a;
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterAltSkipMilkCutscenes, { CVAR_NAME, "IS_RANDO" });