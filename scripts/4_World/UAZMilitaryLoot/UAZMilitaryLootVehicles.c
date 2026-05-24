modded class Offroad_02
{
	override void EEInit()
	{
		super.EEInit();
		UAZMilitaryLoot_QueuePopulate("Offroad_02.EEInit");
	}

	override void EEOnCECreate()
	{
		super.EEOnCECreate();
		UAZMilitaryLoot_QueuePopulate("Offroad_02.EEOnCECreate");
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		UAZMilitaryLoot_QueuePopulate("Offroad_02.AfterStoreLoad");
	}

	protected void UAZMilitaryLoot_QueuePopulate(string reason)
	{
		if (!GetGame().IsServer())
		{
			return;
		}

		Print("[UAZMilitaryLoot] Queue check from " + reason + " for " + GetType());
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UAZMilitaryLoot_PopulateDelayed, 2000, false);
	}

	protected void UAZMilitaryLoot_PopulateDelayed()
	{
		UAZMilitaryLootManager.Get().TryPopulate(this);
	}
}

modded class OffroadHatchback
{
	override void EEInit()
	{
		super.EEInit();
		UAZMilitaryLoot_QueuePopulate("OffroadHatchback.EEInit");
	}

	override void EEOnCECreate()
	{
		super.EEOnCECreate();
		UAZMilitaryLoot_QueuePopulate("OffroadHatchback.EEOnCECreate");
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		UAZMilitaryLoot_QueuePopulate("OffroadHatchback.AfterStoreLoad");
	}

	protected void UAZMilitaryLoot_QueuePopulate(string reason)
	{
		if (!GetGame().IsServer())
		{
			return;
		}

		Print("[UAZMilitaryLoot] Queue check from " + reason + " for " + GetType());
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UAZMilitaryLoot_PopulateDelayed, 2000, false);
	}

	protected void UAZMilitaryLoot_PopulateDelayed()
	{
		UAZMilitaryLootManager.Get().TryPopulate(this);
	}
}

modded class Hatchback_02
{
	override void EEInit()
	{
		super.EEInit();
		UAZMilitaryLoot_QueuePopulate("Hatchback_02.EEInit");
	}

	override void EEOnCECreate()
	{
		super.EEOnCECreate();
		UAZMilitaryLoot_QueuePopulate("Hatchback_02.EEOnCECreate");
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		UAZMilitaryLoot_QueuePopulate("Hatchback_02.AfterStoreLoad");
	}

	protected void UAZMilitaryLoot_QueuePopulate(string reason)
	{
		if (!GetGame().IsServer())
		{
			return;
		}

		Print("[UAZMilitaryLoot] Queue check from " + reason + " for " + GetType());
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UAZMilitaryLoot_PopulateDelayed, 2000, false);
	}

	protected void UAZMilitaryLoot_PopulateDelayed()
	{
		UAZMilitaryLootManager.Get().TryPopulate(this);
	}
}
