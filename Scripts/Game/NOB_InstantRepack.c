//! Since 1.6 the base game repacks by itself, round by round: SCR_InventoryMagazineSlotUI.OnDrop() handles a magazine dropped onto
//! another before ACE Magazine Repack sees it. The game has checked by now that the two fit and picked the right one out of a stack,
//! so hand them to ACE's instant repacking here.
modded class SCR_ChimeraCharacter
{
	//------------------------------------------------------------------------------------------------
	override void AskStartRepackingMagazines(notnull SCR_MagazineComponent sourceMag, notnull SCR_MagazineComponent targetMag)
	{
		SCR_PlayerController controller = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		SCR_InventoryStorageManagerComponent manager = SCR_InventoryStorageManagerComponent.Cast(FindComponent(SCR_InventoryStorageManagerComponent));
		BaseInventoryStorageComponent storageFrom = NOB_GetCarriedStorage(sourceMag);
		BaseInventoryStorageComponent storageTo = NOB_GetCarriedStorage(targetMag);

		// the game only repacks what the player carries: let it refuse the rest
		if (!controller || !manager || !storageFrom || !storageTo)
		{
			super.AskStartRepackingMagazines(sourceMag, targetMag);
			return;
		}

		manager.PlayItemSound(targetMag.GetOwner(), SCR_SoundEvent.SOUND_PICK_UP);
		if (Replication.IsServer())
			controller.ACE_MagRepack_Repack(sourceMag, targetMag, manager, storageTo, storageFrom);
		else
			controller.ACE_MagRepack_RequestRepack(sourceMag, targetMag, manager, storageTo, storageFrom);
	}

	//------------------------------------------------------------------------------------------------
	//! The storage that holds the magazine, null when this character does not carry it
	protected BaseInventoryStorageComponent NOB_GetCarriedStorage(notnull SCR_MagazineComponent magazine)
	{
		IEntity owner = magazine.GetOwner();
		if (owner.GetRootParent() != this)
			return null;

		InventoryItemComponent item = InventoryItemComponent.Cast(owner.FindComponent(InventoryItemComponent));
		if (!item || !item.GetParentSlot())
			return null;

		return item.GetParentSlot().GetStorage();
	}
}
