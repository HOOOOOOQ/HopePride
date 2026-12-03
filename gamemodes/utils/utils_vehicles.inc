#define MAX_VEHICLE_MODELS							212
#define INVALID_SEAT_ID 						-1

#define IsValidVehicleModelID(%0)				(400 <= (%0) <= 611)

new bool:VehicleHealthSecurity[MAX_VEHICLES] = false, Float:VehicleHealthSecurityData[MAX_VEHICLES] = 1000.0;

new const g_arrVehicleNames[][] =
{
	"Landstalker", "Bravura", "Buffalo", "Linerunner", "Pereniel", "Sentinel", "Dumper", "Firetruck", "Trashmaster", 
	"Stretch", "Manana", "Infernus", "Voodoo", "Pony", "Mule", "Cheetah", "Ambulance", "Leviathan", "Moonbeam", 
	"Esperanto", "Taxi", "Washington", "Bobcat", "Mr Whoopee", "BF Injection", "Hunter", "Premier", "Enforcer", 
	"Securicar", "Banshee", "Predator", "Bus", "Rhino", "Barracks", "Hotknife", "Trailer", "Previon", "Coach", 
	"Cabbie", "Stallion", "Rumpo", "RC Bandit", "Romero", "Packer", "Monster", "Admiral", "Squalo", "Seasparrow",
	"Pizzaboy", "Tram", "Trailer", "Turismo", "Speeder", "Reefer", "Tropic", "Flatbed", "Yankee", "Caddy", "Solair", 
	"Berkley's RC Van", "Skimmer", "PCJ-600", "Faggio", "Freeway", "RC Baron", "RC Raider", "Glendale", "Oceanic", 
	"Sanchez", "Sparrow", "Patriot", "Quad", "Coastguard", "Dinghy", "Hermes", "Sabre", "Rustler", "ZR-350", "Walton", 
	"Regina", "Comet", "BMX", "Burrito", "Camper", "Marquis", "Baggage", "Dozer", "Maverick", "News Chopper", "Rancher", 
	"FBI Rancher", "Virgo", "Greenwood", "Jetmax", "Hotring", "Sandking", "Blista", "Police Maverick", 
	"Boxville", "Benson", "Mesa", "RC Goblin", "Hotring-Racer", "Hotring-Racer", "Bloodring-Banger", "Rancher", 
	"Super-GT", "Elegant", "Journey", "Bike", "Mountain Bike", "Beagle", "Cropdust", "Stunt", "Tanker", "RoadTrain", 
	"Nebula", "Majestic", "Buccaneer", "Shamal", "Hydra", "FCR-900", "NRG-500", "HPV1000", "Cement Truck", "Tow Truck", 
	"Fortune", "Cadrona", "FBI Truck", "Willard", "Forklift", "Tractor", "Combine", "Feltzer", "Remington", "Slamvan", 
	"Blade", "Freight", "Streak", "Vortex", "Vincent", "Bullet", "Clover", "Sadler", "Firetruck", "Hustler", "Intruder", 
	"Primo", "Cargobob", "Tampa", "Sunrise", "Merit", "Utility", "Nevada", "Yosemite", "Windsor", "Monster Truck A", "Monster Truck B", 
	"Uranus", "Jester", "Sultan", "Stratum", "Elegy", "Raindance", "RC Tiger", "Flash", "Tahoma", "Savanna", "Bandito", 
	"Freight", "Trailer", "Kart", "Mower", "Duneride", "Sweeper", "Broadway", "Tornado", "AT-400", "DFT-30", 
	"Huntley", "Stafford", "BF-400", "Newsvan", "Tug", "Trailer", "Emperor", "Wayfarer", "Euros", "Hotdog", "Club", 
	"Trailer", "Trailer", "Andromada", "Dodo", "RC Cam", "Launch", "LSPD Car", "SFPD Car", "LVPD Car", 
	"Police Ranger", "Picador", "S.W.A.T. Van", "Alpha", "Phoenix", "Glendale", "Sadler", "Luggage Trailer", "Luggage Trailer", "Stair Trailer", 
	"Boxville", "Farm Plow", "Utility Trailer"
};

enum NeonOffset {
	Float:NeonX,
	Float:NeonY,
	Float:NeonZ
};

#define MAX_PRIVATE_VEHICLE 1800
#define MAX_PLAYER_VEHICLE 4
#define MAX_FUEL_FULL 1000

#define MAX_BAGASI_ITEMS 100

// Box motor: item inventory yang dipasang di sepeda motor.
// Isi box memakai tabel/array bagasi kendaraan, dibatasi 2 kg.
#define VEHICLE_BOX_ITEM_NAME       "Box Motor"
#define VEHICLE_BOX_ITEM_MODEL      2912
#define VEHICLE_BOX_MAX_WEIGHT_KG   2

// Objek 3D box di belakang motor. Offset bisa dioverride per model
// lewat tabel `vehicle_box_offsets` (lihat sql/vehicle_box.sql).
#define VEHICLE_BOX_MAX_MODEL_ID    612
#define VEHICLE_BOX_DEFAULT_X       0.000
#define VEHICLE_BOX_DEFAULT_Y       -0.780
#define VEHICLE_BOX_DEFAULT_Z       0.600

#define MAX_VEHICLE_NEON_SLOT						3
#define RED_NEON									18647
#define BLUE_NEON									18648
#define GREEN_NEON									18649
#define YELLOW_NEON									18650
#define PINK_NEON 									18651
#define WHITE_NEON									18652

enum e_VehCore
{
	Float:vCoreHealth,
	vCoreFuel,
	bool:vCoreLocked,
	vCoreDamage[4],
	Float:vSpeedLimit,
	bool:vUsedSL,
	vWorld,
	vInterior,
	bool:vIsBlink,
	bool:vIsDeath,
	vBlink,
	bool:vIsBodyUpgraded,
	bool:vIsBodyBroken,
	Float:vMaxHealth,

	bool:vIsRemoted,
	vRemotedType,
	vRemotedCount,

	STREAMER_TAG_OBJECT:pizzaBox[10]
};
new VehicleCore[MAX_VEHICLES][e_VehCore];

enum e_VehDetails
{
	pVehID, //id database
	pVehOwnerID, //id pemilik sesuai pID
	pVehModelID, //model id kendaraan
	pVehPrice, //harga kendaraan ketika pembelian
	pVehParked, //id garkot tempat kendaraan di simpan
	pVehFamGarage, //id garasi family
	pVehHouseGarage, //id garasi rumah
	pVehRentTime,
	pVehRental,
	pVehPlate[64],
	pVehPlateTime,
	Float:pVehHealth,
	bool:pVehLocked,
	pVehFuel,
	pVehMod[17],
	pVehDamage[4],
	Float:pVehPos[4],
	pVehNeon,
	pVehPaintjob,
	pVehColor1,
	pVehColor2,
	pVehWorld,
	pVehInterior,
	bool:pVehImpounded,
	pVehImpoundDuration,
	pVehImpoundFee,
	pVehImpoundReason[128],
	bool:pVehInsuranced,
	bool:pVehTireLocked,
	bool:pVehBodyUpgraded,
	bool:pVehBodyBroken,
	Float:pVehMaxHealth,
	pVehJDMGarage,
	
	//not save
	STREAMER_TAG_3D_TEXT_LABEL:pVehTireLockLabel,
	pVehToySelected,
	bool:pVehHandbraked,
	pVehPhysic
};
new PlayerVehicle[MAX_PRIVATE_VEHICLE][e_VehDetails],
	Iterator:PvtVehicles<MAX_PRIVATE_VEHICLE + 1>;

enum e_vehiclebagasi
{
    vehicleBagasiID,
	vehicleBagasiVDBID,
    vehicleBagasiTemp[32],
    vehicleBagasiModel,
    vehicleBagasiQuant,

	//not save
	bool:vehicleBagasiExists
};
new VehicleBagasi[MAX_PRIVATE_VEHICLE][MAX_BAGASI_ITEMS][e_vehiclebagasi];

// Status box motor terpasang (disimpan di player_vehicles.PVeh_Box).
new bool:VehicleBoxInstalled[MAX_PRIVATE_VEHICLE];

// Status kunci box motor (disimpan di player_vehicles.PVeh_BoxLock).
new bool:VehicleBoxLocked[MAX_PRIVATE_VEHICLE];

// Objek box motor yang ditempel di belakang motor.
// Attach/destroy-nya ada di core/vehicles/vehicle_box.inc.
new STREAMER_TAG_OBJECT:VehicleBoxObject[MAX_PRIVATE_VEHICLE];
new VehicleBoxPhysic[MAX_PRIVATE_VEHICLE] = {-1, ...};
new bool:VehicleBoxEditing[MAX_PRIVATE_VEHICLE];
new VehicleBoxObjModel[VEHICLE_BOX_MAX_MODEL_ID];
new Float:VehicleBoxObjOffset[VEHICLE_BOX_MAX_MODEL_ID][6];

forward VehicleBox_AttachObject(carid);
forward VehicleBox_DestroyObject(carid);

enum e_VehicleHolster
{
	vHolsterID,
	bool:vHolsterTaken,
	vHolsterWeaponID,
	vHolsterWeaponAmmo,
	vHolsterWeaponAmmoType
};
new VehicleHolster[MAX_PRIVATE_VEHICLE][e_VehicleHolster][3];

new vehicleFlashTimer[MAX_PRIVATE_VEHICLE] = {-1, ...};
new vehicleFlashCount[MAX_PRIVATE_VEHICLE] = {0, ...}; 

// Di bagian enum, tambahkan ini
enum e_VehicleKeys
{
    vKeyID,                 // ID database
    vKeyVehicleDBID,        // ID kendaraan (dari player_vehicles)
    vKeyOwnerID,            // ID pemilik asli (pID)
    vKeyHolderID,           // ID pemegang kunci (pID)
    vKeyHolderName[32],     // Nama pemegang kunci
    vKeyExpireTime,         // Waktu expired (0 = permanent)
    vKeyGivenTime           // Waktu pemberian
}

// Variabel untuk menyimpan kunci
new VehicleKeys[MAX_PLAYERS][20][e_VehicleKeys]; // Maksimal 20 kunci per player
new Iterator:VehicleKeyIndex[MAX_PLAYERS] <20>;

/*
new CoreVehicleData[212][E_VEHICLE_CORE_DATA] =
{
	//Windows  	Seats 	Fuel Type   	Trunk Limit (kg)
	{true,		4,		FUEL_DIESEL,	80}, //Landstalker
	{true,		2,		FUEL_PETROL,	35}, //Bravura
	{true,		2,		FUEL_PETROL,	35}, //Buffalo
	{true,		2,		FUEL_DIESEL,	0}, //Linerunner
	{true,		4,		FUEL_PETROL,	70}, //Perenial
	{true,		4,		FUEL_PETROL,	75}, //Sentinel
	{true,		1,		FUEL_DIESEL,	500}, //Dumper
	{true,		2,		FUEL_DIESEL,	35}, //Firetruck
	{true,		2,		FUEL_DIESEL,	35}, //Trashmaster
	{true,		4,		FUEL_PETROL,	35}, //Stretch
	{true,		2,		FUEL_PETROL,	40}, //Manana
	{true,		2,		FUEL_PETROL,	15}, //Infernus
	{true,		2,		FUEL_PETROL,	40}, //Voodoo
	{true,		4,		FUEL_DIESEL,	100}, //Pony
	{true,		2,		FUEL_DIESEL,	225}, //Mule
	{true,		2,		FUEL_PETROL,	15}, //Cheetah
	{true,		4,		FUEL_DIESEL,	40}, //Ambulance
	{true,		2,		FUEL_PETROL,	220}, //Leviathan
	{true,		4,		FUEL_PETROL,	70}, //Moonbeam
	{true,		2,		FUEL_PETROL,	35}, //Esperanto
	{true,		4,		FUEL_PETROL,	35}, //Taxi
	{true,		4,		FUEL_PETROL,	40}, //Washington
	{true,		2,		FUEL_DIESEL,	200}, //Bobcat
	{true,		2,		FUEL_DIESEL,	35}, //Mr Whoopee
	{false,		2,		FUEL_DIESEL,	0}, //BF Injection
	{true,		1,		FUEL_PETROL,	40}, //Hunter
	{true,		4,		FUEL_PETROL,	40}, //Premier
	{true,		4,		FUEL_DIESEL,	150}, //Enforcer
	{true,		4,		FUEL_DIESEL,	150}, //Securicar
	{true,		2,		FUEL_PETROL,	35}, //Banshee
	{false,		1,		FUEL_PETROL,	15}, //Predator
	{false,		8,		FUEL_DIESEL,	10}, //Bus
	{false,		1,		FUEL_DIESEL,	0}, //Rhino
	{true,		2,		FUEL_DIESEL,	250}, //Barracks
	{true,		2,		FUEL_PETROL,	35}, //Hotknife
	{false,		1,		FUEL_NONE,		300}, //Artic Trailer 1
	{true,		2,		FUEL_PETROL,	35}, //Previon
	{false,		8,		FUEL_DIESEL,	10}, //Coach
	{true,		4,		FUEL_PETROL,	35}, //Cabbie
	{true,		2,		FUEL_PETROL,	35}, //Stallion
	{true,		4,		FUEL_DIESEL,	70}, //Rumpo
	{false,		1,		FUEL_PETROL,	0}, //RC Bandit
	{true,		2,		FUEL_PETROL,	35}, //Romero
	{true,		2,		FUEL_DIESEL,	0}, //Packer
	{true,		2,		FUEL_DIESEL,	60}, //Monster
	{true,		4,		FUEL_PETROL,	40}, //Admiral
	{false,		1,		FUEL_PETROL,	25}, //Squallo
	{true,		2,		FUEL_PETROL,	10}, //Seasparrow
	{false,		1,		FUEL_PETROL,	5}, //Pizzaboy
	{false,		1,		FUEL_PETROL,	0}, //Tram
	{false,		1,		FUEL_NONE,		500}, //Artic Trailer 2
	{true,		2,		FUEL_PETROL,	15}, //Turismo
	{false,		1,		FUEL_PETROL,	15}, //Speeder
	{false,		1,		FUEL_PETROL,	30}, //Reefer
	{false,		1,		FUEL_PETROL,	15}, //Tropic
	{true,		2,		FUEL_DIESEL,	300}, //Flatbed
	{true,		2,		FUEL_DIESEL,	250}, //Yankee
	{false,		2,		FUEL_PETROL,	0}, //Caddy
	{true,		4,		FUEL_PETROL,	35}, //Solair
	{true,		4,		FUEL_DIESEL,	0}, //Berkley's RC Van
	{true,		2,		FUEL_PETROL,	0}, //Skimmer
	{false,		1,		FUEL_PETROL,	0}, //PCJ-600
	{false,		1,		FUEL_PETROL,	0}, //Faggio
	{false,		1,		FUEL_PETROL,	0}, //Freeway
	{false,		1,		FUEL_PETROL,	0}, //RC Baron
	{false,		1,		FUEL_PETROL,	0}, //RC Raider
	{true,		4,		FUEL_PETROL,	40}, //Glendale
	{true,		4,		FUEL_PETROL,	40}, //Oceanic
	{false,		1,		FUEL_PETROL,	0}, //Sanchez
	{true,		2,		FUEL_PETROL,	0}, //Sparrow
	{true,		4,		FUEL_DIESEL,	40}, //Patriot
	{false,		2,		FUEL_PETROL,	0}, //Quad
	{false,		1,		FUEL_PETROL,	10}, //Coastguard
	{false,		1,		FUEL_PETROL,	0}, //Dinghy
	{true,		2,		FUEL_PETROL,	40}, //Hermes
	{true,		2,		FUEL_PETROL,	40}, //Sabre
	{false,		1,		FUEL_PETROL,	0}, //Rustler
	{true,		2,		FUEL_PETROL,	35}, //ZR-350
	{true,		2,		FUEL_DIESEL,	150}, //Walton
	{true,		4,		FUEL_DIESEL,	40}, //Regina
	{true,		2,		FUEL_PETROL,	35}, //Comet
	{false,		1,		FUEL_NONE,		0}, //BMX
	{true,		4,		FUEL_DIESEL,	100}, //Burrito
	{true,		3,		FUEL_DIESEL,	40}, //Camper
	{false,		1,		FUEL_PETROL,	0}, //Marquis
	{false,		1,		FUEL_PETROL,	0}, //Baggage
	{false,		1,		FUEL_DIESEL,	0}, //Dozer
	{true,		4,		FUEL_PETROL,	10}, //Maverick
	{true,		2,		FUEL_PETROL,	10}, //SAN News Maverick
	{true,		2,		FUEL_DIESEL,	60}, //Rancher
	{true,		4,		FUEL_DIESEL,	60}, //FBI Rancher
	
	//lanjut
	{true,		2,		FUEL_PETROL,	3}, //Virgo
	{true,		4,		FUEL_PETROL,	3}, //Greenwood
	{false,		1,		FUEL_PETROL,	0}, //Jetmax
	{false,		2,		FUEL_PETROL,	2}, //Hotring Racer
	{true,		2,		FUEL_DIESEL,	4}, //Sandking
	{true,		2,		FUEL_PETROL,	3}, //Blista Compact
	{true,		4,		FUEL_PETROL,	5}, //Police Maverick
	{true,		4,		FUEL_DIESEL,	8}, //Boxville
	{true,		2,		FUEL_DIESEL,	8}, //Benson
	{true,		2,		FUEL_DIESEL,	2}, //Mesa
	{false,		1,		FUEL_PETROL,	0}, //RC Goblin
	{false,		2,		FUEL_PETROL,	2}, //Hotring Racer
	{false,		2,		FUEL_PETROL,	2}, //Hotring Racer
	{false,		2,		FUEL_PETROL,	3}, //Bloodring Banger
	{true,		2,		FUEL_DIESEL,	4}, //Rancher
	{true,		2,		FUEL_PETROL,	2}, //Super GT
	{true,		4,		FUEL_PETROL,	4}, //Elegant
	{true,		2,		FUEL_DIESEL,	10}, //Journey
	{false,		1,		FUEL_NONE,		0}, //Bike
	{false,		1,		FUEL_NONE,		0}, //Mountain Bike
	{true,		2,		FUEL_PETROL,	0}, //Beagle
	{true,		1,		FUEL_PETROL,	0}, //Cropduster
	{true,		1,		FUEL_PETROL,	0}, //Stuntplane
	{true,		2,		FUEL_DIESEL,	0}, //Tanker
	{true,		2,		FUEL_DIESEL,	0}, //Roadtrain
	{true,		4,		FUEL_PETROL,	3}, //Nebula
	{true,		2,		FUEL_PETROL,	3}, //Majestic
	{true,		2,		FUEL_PETROL,	3}, //Buccaneer
	{false,		1,		FUEL_PETROL,	0}, //Shamal
	{false,		1,		FUEL_PETROL,	0}, //Hydra
	{false,		2,		FUEL_PETROL,	1}, //FCR-900
	{false,		2,		FUEL_PETROL,	1}, //NRG-500
	{false,		2,		FUEL_PETROL,	1}, //Cop Bike HPV1000
	{true,		2,		FUEL_DIESEL,	0}, //Cement Truck
	{true,		2,		FUEL_DIESEL,	0}, //Towtruck
	{true,		2,		FUEL_PETROL,	2}, //Fortune
	{true,		2,		FUEL_PETROL,	2}, //Cadrona
	{true,		2,		FUEL_DIESEL,	6}, //FBI Truck
	{true,		4,		FUEL_PETROL,	3}, //Willard
	{false,		1,		FUEL_DIESEL,	0}, //Forklift
	{false,		1,		FUEL_DIESEL,	0}, //Tractor
	{true,		1,		FUEL_DIESEL,	0}, //Combine Harvester
	{true,		2,		FUEL_PETROL,	3}, //Feltzer
	{true,		2,		FUEL_PETROL,	4}, //Remington
	{true,		2,		FUEL_DIESEL,	4}, //Slamvan
	{true,		2,		FUEL_PETROL,	3}, //Blade
	{false,		1,		FUEL_DIESEL,	0}, //Freight (Train)
	{false,		1,		FUEL_DIESEL,	0}, //Brownstreak (Train)
	{false,		1,		FUEL_PETROL,	0}, //Vortex
	{true,		4,		FUEL_PETROL,	3}, //Vincent
	{true,		2,		FUEL_PETROL,	2}, //Bullet
	{true,		2,		FUEL_PETROL,	3}, //Clover
	{true,		2,		FUEL_DIESEL,	5}, //Sadler
	{true,		2,		FUEL_DIESEL,	10}, //Firetruck LA
	{true,		2,		FUEL_PETROL,	3}, //Hustler
	{true,		4,		FUEL_PETROL,	3}, //Intruder
	{true,		4,		FUEL_PETROL,	3}, //Primo
	{false,		2,		FUEL_PETROL,	10}, //Cargobob
	{true,		2,		FUEL_PETROL,	3}, //Tampa
	{true,		4,		FUEL_PETROL,	3}, //Sunrise
	{true,		4,		FUEL_PETROL,	3}, //Merit
	{true,		2,		FUEL_DIESEL,	6}, //Utility Van
	{false,		1,		FUEL_PETROL,	8}, //Nevada
	{true,		2,		FUEL_DIESEL,	6}, //Yosemite
	{true,		2,		FUEL_PETROL,	2}, //Windsor
	{true,		2,		FUEL_DIESEL,	5}, //Monster "A"
	{true,		2,		FUEL_DIESEL,	5}, //Monster "B"
	{true,		2,		FUEL_PETROL,	3}, //Uranus
	{true,		2,		FUEL_PETROL,	3}, //Jester
	{true,		4,		FUEL_PETROL,	4}, //Sultan
	{true,		4,		FUEL_PETROL,	4}, //Stratum
	{true,		2,		FUEL_PETROL,	3}, //Elegy
	{false,		2,		FUEL_PETROL,	10}, //Raindance
	{false,		1,		FUEL_PETROL,	0}, //RC Tiger
	{true,		2,		FUEL_PETROL,	3}, //Flash
	{true,		4,		FUEL_PETROL,	3}, //Tahoma
	{true,		4,		FUEL_PETROL,	3}, //Savanna
	{false,		1,		FUEL_PETROL,	0}, //Bandito
	{false,		1,		FUEL_NONE,		0}, //Freight Flat Trailer (Train)
	{false,		4,		FUEL_NONE,		0}, //Streak Trailer (Train)
	{false,		1,		FUEL_PETROL,	0}, //Kart
	{false,		1,		FUEL_DIESEL,	0}, //Mower
	{true,		2,		FUEL_DIESEL,	8}, //Dune
	{true,		1,		FUEL_DIESEL,	0}, //Sweeper
	{true,		2,		FUEL_PETROL,	3}, //Broadway
	{true,		2,		FUEL_PETROL,	3}, //Tornado
	{false,		1,		FUEL_PETROL,	8}, //AT400
	{true,		2,		FUEL_DIESEL,	0}, //DFT-30
	{true,		4,		FUEL_DIESEL,	5}, //Huntley
	{true,		4,		FUEL_PETROL,	4}, //Stafford
	{false,		1,		FUEL_PETROL,	1}, //BF-400
	{true,		4,		FUEL_DIESEL,	7}, //Newsvan
	{true,		1,		FUEL_PETROL,	0}, //Tug
	{false,		1,		FUEL_NONE,		0}, //Petrol Trailer
	{true,		4,		FUEL_PETROL,	3}, //Emperor
	{false,		2,		FUEL_PETROL,	1}, //Wayfarer
	{true,		2,		FUEL_PETROL,	2}, //Euros
	{true,		2,		FUEL_DIESEL,	5}, //Hotdog
	{true,		2,		FUEL_PETROL,	3}, //Club
	{false,		1,		FUEL_NONE,		0}, //Freight Box Trailer (Train)
	{false,		1,		FUEL_NONE,		10}, //Article Trailer 3
	{false,		1,		FUEL_PETROL,	10}, //Andromada
	{true,		2,		FUEL_PETROL,	2}, //Dodo
	{false,		1,		FUEL_PETROL,	0}, //RC Cam
	{false,		1,		FUEL_PETROL,	0}, //Launch
	{true,		4,		FUEL_PETROL,	4}, //Police Car (LSPD)
	{true,		4,		FUEL_PETROL,	4}, //Police Car (SFPD)
	{true,		4,		FUEL_PETROL,	4}, //Police Car (LVPD)
	{true,		2,		FUEL_DIESEL,	5}, //Police Ranger
	{true,		2,		FUEL_PETROL,	3}, //Picador
	{false,		2,		FUEL_DIESEL,	5}, //S.W.A.T.
	{true,		2,		FUEL_PETROL,	2}, //Alpha
	{true,		2,		FUEL_PETROL,	2}, //Phoenix
	{true,		4,		FUEL_PETROL,	3}, //Glendale Shit
	{true,		4,		FUEL_PETROL,	4}, //Sadler Shit
	{false,		1,		FUEL_NONE,		0}, //Baggage Trailer "A"
	{false,		1,		FUEL_NONE,		0}, //Baggage Trailer "B"
	{false,		1,		FUEL_NONE,		0}, //Tug Stairs Trailer
	{true,		4,		FUEL_DIESEL,	8}, //Boxville
	{false,		1,		FUEL_NONE,		0}, //Farm Trailer
	{false,		1,		FUEL_NONE,		0} //Utility Trailer
};
*/

IsStingerVehicle(vehicleid)
{
	if(IsAPlane(vehicleid) || IsAHelicopter(vehicleid) || IsABoat(vehicleid)) return false;
	return true;
}

IsABike(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 448, 461..463, 468, 521..523, 581, 586, 481, 509, 510: return 1;
    }
    return 0;
}

IsVehicleEmpty(vehicleid)
{
	for(new i=0; i<MAX_PLAYERS; i++)
	{
		if(IsPlayerInVehicle(i, vehicleid)) return 0;
	}
	return 1;
}

IsABoat(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595: return 1;
    }
    return 0;
}

IsLSPDVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_LSPD]) return 1;
	}
	return 0;
}

IsLSFDVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_LSFD]) return 1;
	}
	return 0;
}

IsSAGOVVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_SAGOV]) return 1;
	}
	return 0;
}

IsPringSewuVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_PRINGSEWU]) return 1;
	}
	return 0;
}

IsDinarbucksVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_DINARBUCKS]) return 1;
	}
	return 0;
}

IsFOX11LAVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_FOX11]) return 1;
	}
	return 0;
}

// IsBintangKejoraVehicle(vehicleid)
// {
// 	foreach(new i : Player)
// 	{
// 		if(vehicleid == PlayerFactionVehicle[i][FACTION_BINTANGKEJORA]) return 1;
// 	}
// 	return 0;
// }

IsUberVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_UBER]) return 1;
	}
	return 0;
}

IsBennysVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_BENNYS]) return 1;
	}
	return 0;
}

IsDriftKingVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_DRIFTKING]) return 1;
	}
	return 0;
}
IsJayaAbadiVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_JAYAABADI]) return 1;
	}
	return 0;
}

IsAPlane(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 460, 464, 476, 511, 512, 513, 519, 520, 553, 577, 592, 593: return 1;
    }
    return 0;
}

IsAHelicopter(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 417, 425, 447, 465, 469, 487, 488, 497, 501, 548, 563: return 1;
    }
    return 0;
}

IsAUnique(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
		case 441, 449, 464, 465, 501, 537, 538: return 1;
	}
	return 0;
}

/*
IsAWheelArch(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
		case 562, 565, 559, 561, 558, 560: return 1;
	}
	return 0;
}
*/

IsATruck(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
	    case 414, 455, 456, 498, 499, 609: return 1;
	    default: return 0;
	}

	return 0;
}

GetEmptyBackSeat(vehicleid)
{
	new bool:Taken[7], Seat, Seats;
	Seats = GetVehicleModelSeats(GetVehicleModel(vehicleid));
	for(new i=0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerInVehicle(i, vehicleid)) //jika ada player di dalam mobil tersebut
        {
            Seat = GetPlayerVehicleSeat(i); //maka kita ambil dia duduk di kursi mana
			Taken[(Seat > 3) ? 3 : Seat] = true;
        }
    }

	for(new d; d < Seats; d++)
	{
        if(!Taken[d] && d != 0 && d != 1)
		{
			return d;
		}
	}
    return INVALID_SEAT_ID;
}

GetEmptySeat(vehicleid)
{
    new bool:Taken[7],Seat,Seats; // [4] ?
    Seats = GetVehicleModelSeats(GetVehicleModel(vehicleid));
    for(new i=0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerInVehicle(i, vehicleid))
        {
            Seat = GetPlayerVehicleSeat(i);
			Taken[(Seat > 3) ? 3 : Seat] = true;
        }
    }

    for(new d; d < Seats; d++)
	{
        if(!Taken[d] && d != 0)
		{
			return d;
		}
	}
    return INVALID_SEAT_ID;
}

GetVehiclePrice(modelid)
{
	new price;
	switch(modelid)
	{
		//light truck
		case 422: price = 2050; //bobcat
    	case 543: price = 1950; //sadler
    	case 478: price = 2000; //walton
    	case 554: price = 4750; //yosemite
    	case 600: price = 2050; //picador

		//heavy truck
		case 414: price = 6500; //mule
    	case 455: price = 5000; //flatbed
    	case 456: price = 4000; //yankee
    	case 499: price = 2000; //benson

		//SUV Wagon
		case 579: price = 2400; //huntley
    	case 400: price = 3400; //landstalker
    	case 404: price = 2400; //perenniel
    	case 489: price = 4000;  //Rancher
    	case 479: price = 2700; //regina
    	case 458: price = 2700; //solair
    	case 418: price = 2400; //Moonbeam
    	case 482: price = 3000;  //Burrito
    	case 459: price = 3200;  //rc van

		//motorbike
		case 462: price = 1200; //Faggio = 1,190.00
    	case 581: price = 2000; //BF-400 = 2,200.00
    	case 521: price = 4500; //FCR-900 = 3,150.00
    	case 461: price = 3000; //PCJ-600 - 2,500.00
    	case 468: price = 1500; //sanchez 1,420.00
    	case 463: price = 3000; //freeway = 1,560.00
    	case 586: price = 1500; //wayfarer = 1,380.00

		//lowrider
		case 536: price = 1700; //blade
    	case 575: price = 1500; //broadway
    	case 534: price = 1700; //remington
    	case 567: price = 5000; //savanna
    	case 412: price = 5000; //voodo
    	case 576: price = 4000; //tornado

		//two door
		case 549: price = 2000; //tampa
    	case 491: price = 3000; //virgo
    	case 480: price = 10000;  //comet
    	case 442: price = 2000; //romero
    	case 439: price = 2500; //stallion
    	case 419: price = 3000; //esperanto
    	case 545: price = 6000; //hustler
    	case 602: price = 4000;  //alpha
    	case 496: price = 3000; //blista compact
    	case 401: price = 4000; //bravura
    	case 527: price = 3000; //cadrona
    	case 533: price = 5000; //feltzer
    	case 526: price = 3000; //fortune
    	case 410: price = 4000;  //manana
    	case 436: price = 3000; //previon
    	case 542: price = 3800; //clover
    	case 475: price = 2500; //sabre
    	case 555: price = 3000; //windsor
    	case 518: price = 2000; //buccaner
    	case 589: price = 5000;   //club
    	case 474: price = 4000;  //hermes
    	case 517: price = 2000; //majestic
    	case 500: price = 5000;  //mesa

		//four door
		case 445: price = 3000; //admiral
    	case 507: price = 2500; //elegant
    	case 492: price = 3000; //greenwood
    	case 585: price = 2000; //emperor
    	case 546: price = 2000; //intruder
    	case 551: price = 2000; //merit
    	case 516: price = 3000; //nebula
    	case 426: price = 3500; //premier
    	case 547: price = 4000; //primo
    	case 405: price = 3000; //sentinel
    	case 580: price = 4500; //stafford
    	case 550: price = 2300; //sunrise
    	case 566: price = 3000; //tahoma
    	case 540: price = 2000; //vincent
    	case 421: price = 2000; //washington
    	case 529: price = 2000; //willard
    	case 561: price = 3000;  //stratum
    	case 560: price = 3000;  //sultan
    	case 467: price = 2000; //oceanic
    	case 466: price = 2000; //glendale
		default: price = 2000;
	}
	return price;
}


stock LockVehicle(vehicleid,status)
{
	new engine,lights,alarm,doors,bonnet,boot,objective;
	GetVehicleParamsEx(vehicleid,engine,lights,alarm,doors,bonnet,boot,objective);
	SetVehicleParamsEx(vehicleid,engine,lights,alarm,status,bonnet,boot,objective);
}

GetValletPrice(modelid)
{
	new price;

	switch(modelid)
	{

		case 448, 461..463, 468, 521, 523, 586, 510: price = 5000;//motorcycle normal

		case 499, 609, 598, 524, 532, 578, 486, 406, 573, 455, 588, 403, 423, 414, 443, 515, 525: price = 15000;//truck

		case 429, 541, 415, 480, 562, 565, 434, 494, 502, 503, 411, 559, 561, 560, 506, 451, 558, 555, 477, 522: price = 10000;//sport vehicle

		case 581, 481, 509: price = 9910;//bicycle

		default: price = 11410;

	}
	return price;

}