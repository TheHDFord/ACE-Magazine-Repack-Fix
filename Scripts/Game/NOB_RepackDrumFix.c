//! ACE Magazine Repack works out what stays in the magazine that is dragged as (from + to) % capacity of the target. That is only
//! right when both hold the same: a full 100-round drum dragged onto an empty 20-round magazine leaves 0, and the drum is deleted.
modded class SCR_PlayerController
{
	//------------------------------------------------------------------------------------------------
	override void ACE_MagRepack_Repack(MagazineComponent fromMag, MagazineComponent toMag, SCR_InventoryStorageManagerComponent managerComp, BaseInventoryStorageComponent storageTo, BaseInventoryStorageComponent storageFrom)
	{
		if (!fromMag || !toMag || !managerComp)
			return;

		int space = toMag.GetMaxAmmoCount() - toMag.GetAmmoCount();
		int rounds = fromMag.GetAmmoCount();

		// everything fits: ACE handles that right
		if (rounds <= space)
		{
			super.ACE_MagRepack_Repack(fromMag, toMag, managerComp, storageTo, storageFrom);
			return;
		}

		if (space <= 0)
			return;

		toMag.SetAmmoCount(toMag.GetMaxAmmoCount());
		fromMag.SetAmmoCount(rounds - space);
		NOB_Restack(toMag.GetOwner(), managerComp, storageTo);
		NOB_Restack(fromMag.GetOwner(), managerComp, storageFrom);
	}

	//------------------------------------------------------------------------------------------------
	//! Takes the magazine out and puts it back, so that the inventory stacks it by its new count. What does not fit stays on the ground.
	protected void NOB_Restack(IEntity magazine, SCR_InventoryStorageManagerComponent managerComp, BaseInventoryStorageComponent storage)
	{
		if (!storage || !managerComp.TryRemoveItemFromInventory(magazine, storage))
			return;

		BaseInventoryStorageComponent target = managerComp.FindStorageForItem(magazine, EStoragePurpose.PURPOSE_ANY);
		if (target)
			managerComp.TryInsertItemInStorage(magazine, target);
	}
}
