#pragma once
#include <Includes/Includes.hpp>
#include <Core/Offsets.hpp>
#include <Core/SDK/SDK.hpp>

namespace Core
{
	namespace Features
	{
		class cSilentAim
		{
		public:
			void HookSilent( );
		};

		class cCustomSilent {
		public:
			auto Inject() -> void;
			auto Toogle(bool toogle) -> void;
			auto ChangeConfig(int Feature, int Value, bool toogle) -> void;
			auto ChangeFov(int FovValue) -> void;
			auto ChangeMissChance(int FovValue) -> void;
		};

		inline cCustomSilent g_CustomSilentAim;
		inline cSilentAim g_SilentAim;

	}
}
