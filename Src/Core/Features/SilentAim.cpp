#include "SilentAim.hpp"

void Core::Features::cSilentAim::HookSilent( ) {
	while ( true ) {
		if ( g_Config.SilentAim->Enabled &&
			g_Config.SilentAim->KeyBind != 0 &&
			GetAsyncKeyState( g_Config.SilentAim->KeyBind ) & 0x8000 &&
			GetForegroundWindow( ) != g_Variables.g_hCheatWindow ) {

			CPed* LocalPlayer = Core::SDK::Pointers::pLocalPlayer;
			if ( !LocalPlayer ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			CPed* Ped = Core::SDK::Game::GetClosestPed(
				g_Config.SilentAim->MaxDistance,
				g_Config.SilentAim->IgnoreNPCs,
				g_Config.SilentAim->OnlyVisible
			);
			if ( !Ped ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			D3DXVECTOR3 HeadPos     = Core::SDK::Game::GetHeadPos( Ped );
			D3DXVECTOR2 HeadScreen  = Core::SDK::Game::WorldToScreen( HeadPos );

			if ( !Core::SDK::Game::IsOnScreen( HeadScreen ) ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			int Fov = ( int ) std::hypot(
				HeadScreen.x - g_Variables.g_vGameWindowCenter.x,
				HeadScreen.y - g_Variables.g_vGameWindowCenter.y
			);

			if ( Fov >= g_Config.SilentAim->FOV ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			if ( !( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 ) ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			uintptr_t Cam = Mem.Read<uintptr_t>( Core::SDK::Pointers::pCamGamePlayDirector + 0x2C0 );
			if ( !Cam ) {
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
				continue;
			}

			D3DXVECTOR3 SavedAngles   = Mem.Read<D3DXVECTOR3>( Cam + 0x40 );
			D3DXVECTOR3 Saved3D       = Mem.Read<D3DXVECTOR3>( Cam + 0x3D0 );
			D3DXVECTOR3 CamPos        = Mem.Read<D3DXVECTOR3>( Cam + 0x60 );

			bool Miss = g_Config.SilentAim->MissChance > Utils::GenRandomInt( 0, 100 );
			float missAngle = ( float ) Utils::GenRandomInt( 0, 628 ) / 100.f;
			float missDist  = ( float ) Utils::GenRandomInt( 30, 60 ) / 100.f;
			D3DXVECTOR3 FinalPos = Miss
				? HeadPos + D3DXVECTOR3( std::cos( missAngle ) * missDist, std::sin( missAngle ) * missDist, 0.f )
				: HeadPos + D3DXVECTOR3( 0.f, 0.f, 0.08f );

			D3DXVECTOR3 SnapDir = FinalPos - CamPos;
			D3DXVec3Normalize( &SnapDir, &SnapDir );

			Mem.Write<D3DXVECTOR3>( Cam + 0x40,  SnapDir );
			Mem.Write<D3DXVECTOR3>( Cam + 0x3D0, SnapDir );

			std::this_thread::sleep_for( std::chrono::milliseconds( 16 ) );

			Mem.Write<D3DXVECTOR3>( Cam + 0x40,  SavedAngles );
			Mem.Write<D3DXVECTOR3>( Cam + 0x3D0, Saved3D );

			while ( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 )
				std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
		}

		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
	}
}

auto Core::Features::cCustomSilent::Inject( ) -> void { }
auto Core::Features::cCustomSilent::Toogle( bool toogle ) -> void { }
auto Core::Features::cCustomSilent::ChangeFov( int FovValue ) -> void { }
auto Core::Features::cCustomSilent::ChangeMissChance( int FovValue ) -> void { }

auto Core::Features::cCustomSilent::ChangeConfig( int Feature, int Value, bool toogle ) -> void {
	if ( Feature == 0 ) Toogle( toogle );
	else if ( Feature == 1 ) ChangeFov( Value );
	else if ( Feature == 2 ) ChangeMissChance( Value );
	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
}
