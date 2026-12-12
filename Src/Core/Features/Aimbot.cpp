#include "Aimbot.hpp"

void Core::Features::cAimbot::SetViewAngles( CPed* Ped, D3DXVECTOR3 BonePos )
{
    uintptr_t Cam = Mem.Read<uintptr_t>( Core::SDK::Pointers::pCamGamePlayDirector + 0x2C0 );
    if ( !Cam ) return;

    D3DXVECTOR3 CamPos          = Mem.Read<D3DXVECTOR3>( Cam + 0x60 );
    D3DXVECTOR3 CurrentAngles   = Mem.Read<D3DXVECTOR3>( Cam + 0x40 );
    D3DXVec3Normalize( &CurrentAngles, &CurrentAngles );

    if ( Core::SDK::Pointers::pLocalPlayer->InVehicle( ) ) {
        uintptr_t CamVehicle = Mem.Read<uintptr_t>( Cam + 0x10 );
        if ( CamVehicle && Mem.Read<float>( CamVehicle + 0x2AC ) == -2.f ) {
            Mem.Write<float>( CamVehicle + 0x2AC, 0.f );
            Mem.Write<float>( CamVehicle + 0x2C0, 111.f );
            Mem.Write<float>( CamVehicle + 0x2C4, 111.f );
        }
    }

    D3DXVECTOR3 TargetAngles = BonePos - CamPos;
    D3DXVec3Normalize( &TargetAngles, &TargetAngles );

    D3DXVECTOR3 FinalAngles;

    if ( g_Config.Aimbot->AimbotSpeed > 1 ) {
        D3DXVECTOR3 Delta = TargetAngles - CurrentAngles;
        FinalAngles.x = CurrentAngles.x + ( Delta.x / ( float ) g_Config.Aimbot->AimbotSpeed );
        FinalAngles.y = CurrentAngles.y + ( Delta.y / ( float ) g_Config.Aimbot->AimbotSpeed );
        FinalAngles.z = CurrentAngles.z + ( Delta.z / ( float ) g_Config.Aimbot->AimbotSpeed );

        D3DXVECTOR3 Cam3D = Mem.Read<D3DXVECTOR3>( Cam + 0x3D0 );
        D3DXVECTOR3 ThirdPerson = FinalAngles;
        ThirdPerson.z = FinalAngles.z - ( CurrentAngles.z - Cam3D.z );

        Mem.Write<D3DXVECTOR3>( Cam + 0x40,  FinalAngles );
        Mem.Write<D3DXVECTOR3>( Cam + 0x3D0, ThirdPerson );
    }
    else {
        Mem.Write<D3DXVECTOR3>( Cam + 0x40,  TargetAngles );
        Mem.Write<D3DXVECTOR3>( Cam + 0x3D0, TargetAngles );
    }
}

void Core::Features::cAimbot::Start( )
{
    while ( true )
    {
        if ( g_Config.Aimbot->Enabled &&
            g_Config.Aimbot->KeyBind &&
            GetAsyncKeyState( g_Config.Aimbot->KeyBind ) & 0x8000 &&
            GetForegroundWindow( ) != g_Variables.g_hCheatWindow )
        {
            CPed* Ped = Core::SDK::Game::GetClosestPed(
                g_Config.Aimbot->MaxDistance,
                g_Config.Aimbot->IgnoreNPCs,
                g_Config.Aimbot->OnlyVisible
            );
            if ( !Ped ) { std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) ); continue; }

            D3DXVECTOR3 HeadPos    = Core::SDK::Game::GetHeadPos( Ped );
            D3DXVECTOR2 ScreenPos  = Core::SDK::Game::WorldToScreen( HeadPos );

            if ( Core::SDK::Game::IsOnScreen( ScreenPos ) ) {
                int Fov = ( int ) std::hypot(
                    ScreenPos.x - g_Variables.g_vGameWindowCenter.x,
                    ScreenPos.y - g_Variables.g_vGameWindowCenter.y
                );
                if ( Fov < g_Config.Aimbot->FOV )
                    SetViewAngles( Ped, HeadPos + D3DXVECTOR3( 0.f, 0.f, 0.08f ) );
            }
        }

        std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
    }
}
