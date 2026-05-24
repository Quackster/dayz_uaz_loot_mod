class UAZMilitaryLootEntry
{
	string TypeName;
	float Chance;
	int MinQuantity;
	int MaxQuantity;

	void UAZMilitaryLootEntry(string typeName, float chance, int minQuantity = 0, int maxQuantity = 0)
	{
		TypeName = typeName;
		Chance = chance;
		MinQuantity = minQuantity;
		MaxQuantity = maxQuantity;
	}
}

class UAZMilitaryLootManager
{
	static const int UAZ_MILITARY_LOOT_RESPAWN_SECONDS = 5;
	static const float UAZ_MILITARY_LOOT_PERIMETER_RADIUS = 5.0;

	protected static ref UAZMilitaryLootManager s_Instance;

	protected ref TStringArray m_MatchingNames;
	protected ref array<ref UAZMilitaryLootEntry> m_LootTable;
	protected ref map<string, int> m_WreckLastSpawnTimes;
	protected bool m_WreckScannerStarted;

	static UAZMilitaryLootManager Get()
	{
		if (!s_Instance)
		{
			s_Instance = new UAZMilitaryLootManager();
		}

		return s_Instance;
	}

	void UAZMilitaryLootManager()
	{
		m_MatchingNames = new TStringArray;
		m_MatchingNames.Insert("Land_Wreck_Uaz");
		m_MatchingNames.Insert("land_wreck_uaz");

		m_LootTable = new array<ref UAZMilitaryLootEntry>;
		m_LootTable.Insert(new UAZMilitaryLootEntry("Ammo_556x45", 0.35, 5, 20));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Ammo_762x39", 0.35, 5, 20));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Ammo_762x54", 0.18, 3, 10));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Mag_AKM_30Rnd", 0.18));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Mag_STANAG_30Rnd", 0.18));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Mag_SVD_10Rnd", 0.08));
		m_LootTable.Insert(new UAZMilitaryLootEntry("BandageDressing", 0.28));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Morphine", 0.12));
		m_LootTable.Insert(new UAZMilitaryLootEntry("CombatKnife", 0.12));
		m_LootTable.Insert(new UAZMilitaryLootEntry("TacticalBaconCan", 0.18));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Canteen", 0.12));
		m_LootTable.Insert(new UAZMilitaryLootEntry("M67Grenade", 0.05));
		m_LootTable.Insert(new UAZMilitaryLootEntry("PlateCarrierVest", 0.04));
		m_LootTable.Insert(new UAZMilitaryLootEntry("Mich2001Helmet", 0.07));
		m_LootTable.Insert(new UAZMilitaryLootEntry("UKAssVest_Black", 0.10));
		m_LootTable.Insert(new UAZMilitaryLootEntry("MilitaryBoots_Black", 0.10));

		m_WreckLastSpawnTimes = new map<string, int>;
	}

	void StartWreckScanner()
	{
		if (m_WreckScannerStarted)
		{
			return;
		}

		m_WreckScannerStarted = true;
		Print("[UAZMilitaryLoot] Wreck scanner started for land_wreck_uaz.");
		GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(ScanForUazWrecksNearPlayers, 5000, true);
	}

	void ScanForUazWrecksNearPlayers()
	{
		array<Man> players = new array<Man>;
		GetGame().GetPlayers(players);

		if (players.Count() == 0)
		{
			return;
		}

		Print("[UAZMilitaryLoot] Scanning for land_wreck_uaz near " + players.Count().ToString() + " player(s).");

		foreach (Man player : players)
		{
			if (!player)
			{
				continue;
			}

			ScanForUazWrecksNearPosition(player.GetPosition());
		}
	}

	protected void ScanForUazWrecksNearPosition(vector position)
	{
		array<Object> objects = new array<Object>;
		array<CargoBase> proxyCargos = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(position, 250.0, objects, proxyCargos);

		foreach (Object objectInRange : objects)
		{
			if (!objectInRange)
			{
				continue;
			}

			if (IsTargetWreckObject(objectInRange))
			{
				PopulateWreck(objectInRange);
			}
		}
	}

	protected bool IsTargetWreckObject(Object wreckObject)
	{
		string objectType = wreckObject.GetType();
		objectType.ToLower();

		return objectType == "land_wreck_uaz";
	}

	protected void PopulateWreck(Object wreckObject)
	{
		string wreckKey = wreckObject.GetPosition().ToString();
		int currentTime = GetGame().GetTime();
		int respawnTimeMs = UAZ_MILITARY_LOOT_RESPAWN_SECONDS * 1000;

		if (m_WreckLastSpawnTimes.Contains(wreckKey))
		{
			int lastSpawnTime = m_WreckLastSpawnTimes.Get(wreckKey);
			if (currentTime - lastSpawnTime < respawnTimeMs)
			{
				return;
			}
		}

		if (HasUsableItemsNearWreck(wreckObject))
		{
			m_WreckLastSpawnTimes.Set(wreckKey, currentTime);
			Print("[UAZMilitaryLoot] Skipped land_wreck_uaz loot respawn because usable item(s) already exist within " + UAZ_MILITARY_LOOT_PERIMETER_RADIUS.ToString() + " meters at " + wreckKey);
			return;
		}

		m_WreckLastSpawnTimes.Set(wreckKey, currentTime);
		Print("[UAZMilitaryLoot] Target vehicle found for land_wreck_uaz");
		Print("[UAZMilitaryLoot] Target vehicle found: " + wreckObject.GetType() + " at " + wreckKey);

		int spawnedCount = 0;
		foreach (UAZMilitaryLootEntry entry : m_LootTable)
		{
			if (Math.RandomFloat01() <= entry.Chance && SpawnEntryNearWreck(wreckObject, entry))
			{
				spawnedCount++;
			}
		}

		if (spawnedCount == 0 && SpawnEntryNearWreck(wreckObject, m_LootTable.Get(Math.RandomInt(0, m_LootTable.Count()))))
		{
			spawnedCount++;
		}

		Print("[UAZMilitaryLoot] Added " + spawnedCount.ToString() + " military loot item(s) around land_wreck_uaz at " + wreckKey);
		Print("[UAZMilitaryLoot] Next land_wreck_uaz loot respawn at this wreck in " + UAZ_MILITARY_LOOT_RESPAWN_SECONDS.ToString() + " seconds.");
	}

	protected bool HasUsableItemsNearWreck(Object wreckObject)
	{
		array<Object> objects = new array<Object>;
		array<CargoBase> proxyCargos = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(wreckObject.GetPosition(), UAZ_MILITARY_LOOT_PERIMETER_RADIUS, objects, proxyCargos);

		foreach (Object objectInRange : objects)
		{
			if (!objectInRange || objectInRange == wreckObject)
			{
				continue;
			}

			ItemBase item = ItemBase.Cast(objectInRange);
			if (!item)
			{
				continue;
			}

			if (item.GetHierarchyParent())
			{
				continue;
			}

			if (item.GetHealthLevel() == GameConstants.STATE_RUINED)
			{
				continue;
			}

			Print("[UAZMilitaryLoot] Found existing usable item near land_wreck_uaz: " + item.GetType());
			return true;
		}

		return false;
	}

	void TryPopulate(CarScript vehicle)
	{
		if (!vehicle)
		{
			return;
		}

		if (!IsTargetVehicle(vehicle))
		{
			return;
		}

		Print("[UAZMilitaryLoot] Target vehicle found: " + vehicle.GetType());

		if (HasExistingMilitaryLoot(vehicle))
		{
			Print("[UAZMilitaryLoot] Skipped " + vehicle.GetType() + " because military loot is already present.");
			return;
		}

		int spawnedCount = 0;
		foreach (UAZMilitaryLootEntry entry : m_LootTable)
		{
			if (Math.RandomFloat01() <= entry.Chance && SpawnEntry(vehicle, entry))
			{
				spawnedCount++;
			}
		}

		if (spawnedCount == 0)
		{
			if (SpawnEntry(vehicle, m_LootTable.Get(Math.RandomInt(0, m_LootTable.Count()))))
			{
				spawnedCount++;
			}
		}

		Print("[UAZMilitaryLoot] Added " + spawnedCount.ToString() + " military loot item(s) to " + vehicle.GetType());
	}

	protected bool IsTargetVehicle(CarScript vehicle)
	{
		string vehicleType = vehicle.GetType();

		foreach (string matchingName : m_MatchingNames)
		{
			if (vehicleType == matchingName || vehicleType.Contains(matchingName))
			{
				return true;
			}
		}

		return false;
	}

	protected bool HasExistingMilitaryLoot(CarScript vehicle)
	{
		CargoBase cargo = vehicle.GetInventory().GetCargo();
		if (!cargo)
		{
			return false;
		}

		for (int itemIndex = 0; itemIndex < cargo.GetItemCount(); itemIndex++)
		{
			EntityAI cargoItem = cargo.GetItem(itemIndex);
			if (!cargoItem)
			{
				continue;
			}

			foreach (UAZMilitaryLootEntry entry : m_LootTable)
			{
				if (cargoItem.GetType() == entry.TypeName)
				{
					return true;
				}
			}
		}

		return false;
	}

	protected bool SpawnEntry(CarScript vehicle, UAZMilitaryLootEntry entry)
	{
		if (!entry)
		{
			return false;
		}

		EntityAI item = vehicle.GetInventory().CreateInInventory(entry.TypeName);
		if (!item)
		{
			Print("[UAZMilitaryLoot] Failed to create " + entry.TypeName + " in " + vehicle.GetType());
			return false;
		}

		if (entry.MaxQuantity > 0)
		{
			ItemBase quantityItem = ItemBase.Cast(item);
			if (quantityItem)
			{
				quantityItem.SetQuantity(Math.RandomInt(entry.MinQuantity, entry.MaxQuantity + 1));
			}
		}

		return true;
	}

	protected bool SpawnEntryNearWreck(Object wreckObject, UAZMilitaryLootEntry entry)
	{
		if (!wreckObject || !entry)
		{
			return false;
		}

		vector basePosition = wreckObject.GetPosition();
		float angle = Math.RandomFloatInclusive(0.0, Math.PI2);
		float distance = Math.RandomFloatInclusive(1.5, UAZ_MILITARY_LOOT_PERIMETER_RADIUS - 1.5);
		vector spawnPosition = basePosition + Vector(Math.Cos(angle) * distance, 0, Math.Sin(angle) * distance);
		spawnPosition[1] = GetGame().SurfaceY(spawnPosition[0], spawnPosition[2]);

		EntityAI item = EntityAI.Cast(GetGame().CreateObjectEx(entry.TypeName, spawnPosition, ECE_PLACE_ON_SURFACE));
		if (!item)
		{
			Print("[UAZMilitaryLoot] Failed to create " + entry.TypeName + " near land_wreck_uaz at " + basePosition.ToString());
			return false;
		}

		if (entry.MaxQuantity > 0)
		{
			ItemBase quantityItem = ItemBase.Cast(item);
			if (quantityItem)
			{
				quantityItem.SetQuantity(Math.RandomInt(entry.MinQuantity, entry.MaxQuantity + 1));
			}
		}

		item.PlaceOnSurface();
		return true;
	}
}
