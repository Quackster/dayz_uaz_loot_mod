class CfgPatches
{
	class UAZMilitaryLoot
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Vehicles_Wheeled"
		};
	};
};

class CfgMods
{
	class UAZMilitaryLoot
	{
		dir = "UAZMilitaryLoot";
		name = "UAZ Military Loot";
		credits = "";
		author = "Codex";
		authorID = "";
		version = "1.0.0";
		extra = 0;
		type = "mod";
		dependencies[] = {"World", "Mission"};

		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"UAZMilitaryLoot/scripts/4_World"};
			};

			class missionScriptModule
			{
				value = "";
				files[] = {"UAZMilitaryLoot/scripts/5_Mission"};
			};
		};
	};
};
