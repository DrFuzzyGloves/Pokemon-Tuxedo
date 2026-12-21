@ Later visits skip the first-region errands and open the other region's start.

RegionHooks_EventScript_PrepareKantoLaterVisit::
	special GetPlayerStartRegion
	goto_if_ne VAR_RESULT, REGION_HOENN, Common_EventScript_NopReturn
	setflag FLAG_KANTO_LATER_VISIT
	goto_if_ne VAR_MAP_SCENE_PALLET_TOWN_OAK, 0, Common_EventScript_NopReturn
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
	return

RegionHooks_EventScript_PrepareHoennLaterVisit::
	goto_if_set FLAG_HOENN_SECOND_PASS, RegionHooks_EventScript_ApplyHoennLaterVisit
	special GetPlayerStartRegion
	goto_if_ne VAR_RESULT, REGION_KANTO, Common_EventScript_NopReturn
	setflag FLAG_HOENN_SECOND_PASS
RegionHooks_EventScript_ApplyHoennLaterVisit::
	goto_if_set FLAG_HOENN_SECOND_STARTER_CHOSEN, RegionHooks_EventScript_HoennLaterVisitAfterStarter
	setflag FLAG_HIDE_ROUTE_101_BIRCH
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_RESCUED_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	return

RegionHooks_EventScript_HoennLaterVisitAfterStarter::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL1_SP
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL2_SP
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL3_SP
	setflag FLAG_HIDE_ROUTE_101_BIRCH
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_ROUTE101_STATE, 3
	return

RegionHooks_EventScript_StrangerDialog::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, RegionHooks_EventScript_StrangerFromKanto
	msgbox RegionHooks_Text_NeedToWriteDialog, MSGBOX_DEFAULT
	return

RegionHooks_EventScript_StrangerFromKanto::
	msgbox RegionHooks_Text_NeedToWriteDialog, MSGBOX_DEFAULT
	return

RegionHooks_Text_NeedToWriteDialog:
	.string "you need to write this dialog$"

RegionHooks_Text_AlreadyChosen:
	.string "you've already chosen$"

@ Region Ticket: one gift, harbor trips, and the lab journey choice.
RegionTicket_EventScript_GiveIfNeeded::
	callnative Special_HasRegionTicket
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	checkitemspace ITEM_REGION_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	return

RegionTicket_EventScript_GiveOak::
	call RegionTicket_EventScript_GiveIfNeeded
	callnative Special_HasRegionTicket
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	checkitemspace ITEM_REGION_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox RegionTicket_Text_OakChampionsGetTicket, MSGBOX_DEFAULT
	giveitem_msg RegionTicket_Text_ReceivedRegionTicket, ITEM_REGION_TICKET, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

RegionTicket_EventScript_GiveWallace::
	call RegionTicket_EventScript_GiveIfNeeded
	callnative Special_HasRegionTicket
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	checkitemspace ITEM_REGION_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox RegionTicket_Text_WallaceChampionsGetTicket, MSGBOX_DEFAULT
	giveitem_msg RegionTicket_Text_ReceivedRegionTicket, ITEM_REGION_TICKET, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

RegionTravel_EventScript_CanOfferHoenn::
	setvar VAR_RESULT, FALSE
	checkitem ITEM_REGION_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_set FLAG_KANTO_CHAMPION, RegionTravel_EventScript_OfferYes
	goto_if_unset FLAG_SYS_GAME_CLEAR, RegionTravel_EventScript_OfferNo
RegionTravel_EventScript_OfferYes::
	setvar VAR_RESULT, TRUE
	return

RegionTravel_EventScript_CanOfferKanto::
	setvar VAR_RESULT, FALSE
	checkitem ITEM_REGION_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_CHAMPION, RegionTravel_EventScript_OfferYes
	goto_if_unset FLAG_SYS_GAME_CLEAR, RegionTravel_EventScript_OfferNo
	goto RegionTravel_EventScript_OfferYes

RegionTravel_EventScript_OfferNo::
	setvar VAR_RESULT, FALSE
	return

RegionTravel_EventScript_GoHoenn::
	fadescreen FADE_TO_BLACK
	msgbox RegionTicket_Text_ArrivedLittleroot, MSGBOX_DEFAULT
	call RegionHooks_EventScript_ForceHoennLaterVisit
	setflag FLAG_REGION_TRAVEL_PENDING
	clearflag FLAG_REGION_LAB_CHOICE_DONE
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	end

RegionTravel_EventScript_GoKanto::
	fadescreen FADE_TO_BLACK
	msgbox RegionTicket_Text_ArrivedPallet, MSGBOX_DEFAULT
	call RegionHooks_EventScript_ForceKantoLaterVisit
	callnative Special_EnsureRivalNamedGary
	setflag FLAG_REGION_TRAVEL_PENDING
	clearflag FLAG_REGION_LAB_CHOICE_DONE
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 11
	waitstate
	end

RegionHooks_EventScript_ForceHoennLaterVisit::
	setflag FLAG_HOENN_SECOND_PASS
	goto RegionHooks_EventScript_ApplyHoennLaterVisit

RegionHooks_EventScript_ForceKantoLaterVisit::
	setflag FLAG_KANTO_LATER_VISIT
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 0
	clearflag FLAG_KANTO_LATER_STARTER_CHOSEN
	return

RegionTravel_EventScript_LabChoice::
	msgbox RegionTicket_Text_LabChoice, MSGBOX_DEFAULT
	dynmultipush RegionTicket_Text_MenuJourney, 0
	dynmultipush RegionTicket_Text_MenuCurated, 1
	dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	compare VAR_RESULT, 1
	goto_if_eq RegionTravel_EventScript_CuratedParty
	compare VAR_RESULT, 0
	goto_if_ne Common_EventScript_NopReturn
	callnative Special_ClearRegionTravelLabReturn
	clearflag FLAG_REGION_TRAVEL_PENDING
	setflag FLAG_REGION_LAB_CHOICE_DONE
	return

RegionTravel_EventScript_CuratedParty::
	callnative Special_GetCurrentRegionForTravel
	copyvar VAR_0x8004, VAR_RESULT
	callnative Special_SetRegionTravelLabReturn
	compare VAR_RESULT, REGION_KANTO
	call_if_eq RegionTravel_EventScript_SetKantoReset
	compare VAR_RESULT, REGION_HOENN
	call_if_eq RegionTravel_EventScript_SetHoennReset
	goto EventScript_ResetPlus_CheckDaycare
	end

RegionTravel_EventScript_SetKantoReset::
	callnative Special_SetResetStartKanto
	return

RegionTravel_EventScript_SetHoennReset::
	callnative Special_SetResetStartHoenn
	return

RegionTravel_EventScript_FinishLabReturn::
	callnative Special_GetResetStartRegion
	compare VAR_RESULT, REGION_KANTO
	goto_if_eq RegionTravel_EventScript_ReturnOakLab
	call RegionHooks_EventScript_ForceHoennLaterVisit
	setflag FLAG_REGION_LAB_CHOICE_DONE
	setflag FLAG_BIRCHS_LAB_SP_BALLS_OFFERED
	clearflag FLAG_REGION_TRAVEL_PENDING
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	end

RegionTravel_EventScript_ReturnOakLab::
	call RegionHooks_EventScript_ForceKantoLaterVisit
	callnative Special_EnsureRivalNamedGary
	setflag FLAG_REGION_LAB_CHOICE_DONE
	clearflag FLAG_REGION_TRAVEL_PENDING
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 11
	waitstate
	end

RegionTicket_Text_OakChampionsGetTicket:
	.string "Oak: Champions get a ticket to\n"
	.string "other regions.$"

RegionTicket_Text_WallaceChampionsGetTicket:
	.string "Wallace: Champions get a ticket to\n"
	.string "other regions.$"

RegionTicket_Text_ReceivedRegionTicket:
	.string "{PLAYER} received the Region Ticket!$"

RegionTicket_Text_AskTravelHoenn:
	.string "Your Region Ticket can take you\n"
	.string "to Hoenn. Travel there?$"

RegionTicket_Text_AskTravelKanto:
	.string "Your Region Ticket can take you\n"
	.string "to Kanto. Travel there?$"

RegionTicket_Text_ArrivedLittleroot:
	.string "You arrived and got transport\n"
	.string "to Littleroot Town.$"

RegionTicket_Text_ArrivedPallet:
	.string "You arrived and got transport\n"
	.string "to Pallet Town.$"

RegionTicket_Text_LabChoice:
	.string "You can choose a starter and begin\n"
	.string "your journey, or take a curated\l"
	.string "party for this region.$"

RegionTicket_Text_MenuJourney:
	.string "Starter journey$"

RegionTicket_Text_MenuCurated:
	.string "Curated party$"
