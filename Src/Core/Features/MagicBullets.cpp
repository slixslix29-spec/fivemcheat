#include "MagicBullets.hpp"

uintptr_t Core::Features::cMagicBullets::GetCWeaponObj()
{
	//Atualizar Offsets
	CWeaponManager* WeaponMgr = Core::SDK::Pointers::pLocalPlayer->GetWeaponManager();
	auto CObject = Mem.Read<uintptr_t>((uintptr_t)WeaponMgr + g_Offsets.m_CObject);

	return Mem.Read<uintptr_t>(CObject + g_Offsets.m_CWeapon);
}

void Core::Features::cMagicBullets::Initialize()
{
	CWeapon = this->GetCWeaponObj();
	if (!CWeapon || !g_Offsets.m_MagicBulletsPatch) return;

	Mem.PatchFunc(g_Offsets.m_MagicBulletsPatch, 4);
}

void Core::Features::cMagicBullets::Restore()
{
	std::vector<uint8_t> UpdateMuzzlePosTable
	{
		0x0F, 0x29, 0x4F, 0x20 //movaps [rdi+20], xmm1
	};

	Mem.WriteBytes(g_Offsets.m_MagicBulletsPatch, UpdateMuzzlePosTable);
}

void Core::Features::cMagicBullets::Start()
{
	while (true)
	{
		if (g_Config.MagicBullet->Enabled && g_Config.MagicBullet->KeyBind && GetAsyncKeyState(g_Config.MagicBullet->KeyBind) & 0x8000 && GetForegroundWindow() != g_Variables.g_hCheatWindow)
		{

			CPed* Ped = Core::SDK::Game::GetClosestPed(g_Config.MagicBullet->MaxDistance, g_Config.MagicBullet->IgnoreNPCs, false);
			if (!Ped) { continue; }

			D3DXVECTOR3 HeadPos = Core::SDK::Game::GetHeadPos( Ped );
			D3DXVECTOR2 HeadToScreen = Core::SDK::Game::WorldToScreen(HeadPos);

			if (Core::SDK::Game::IsOnScreen(HeadToScreen))
			{
				{

					if (!Initialized) {
						Initialize();
						Initialized = true;
					}

					bool Miss = g_Config.MagicBullet->MissChance > Utils::GenRandomInt( 0, 100 );
					float missAngle = ( float ) Utils::GenRandomInt( 0, 628 ) / 100.f;
					float missDist  = ( float ) Utils::GenRandomInt( 20, 50 ) / 100.f;
					D3DXVECTOR3 missOffset( std::cos( missAngle ) * missDist, std::sin( missAngle ) * missDist, 0.f );
					auto FinalPos = Miss ? HeadPos + missOffset : HeadPos + D3DXVECTOR3( 0.f, 0.f, 0.08f );


					Mem.Write(CWeapon + 0x20, FinalPos);
				}
				/*else {
					if ( Initialized ) {
						Restore( );
						Initialized = false;
					}
				}*/
			}
			else {
				if (Initialized) {
					Restore();
					Initialized = false;
				}
			}
		}
		else
		{
			if (Initialized) {
				Restore();
				Initialized = false;
			}
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}