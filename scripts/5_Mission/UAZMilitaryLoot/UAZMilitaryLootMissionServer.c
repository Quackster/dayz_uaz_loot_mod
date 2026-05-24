modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();

		Print("[UAZMilitaryLoot] MissionServer.OnInit marker: UAZ Military Loot scripts are loaded.");

		if (GetGame().ConfigIsExisting("CfgVehicles Land_Wreck_Uaz"))
		{
			Print("[UAZMilitaryLoot] Target vehicle found for land_wreck_uaz");
		}

		UAZMilitaryLootManager.Get().StartWreckScanner();
	}
}
