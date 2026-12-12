#pragma once

#define CURL_STATIC_LIB
#define IMGUI_DEFINE_MATH_OPERATORS
#define M_PI 3.14159265358979323846
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#pragma warning(push)
#pragma warning(disable: 4005)
#include <Windows.h>
#include <TlHelp32.h>
#include <d3d11.h>
#include <d3dx11.h>
#include <D3DX11tex.h>
#include <D3dx9math.h>
#pragma warning(pop)

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include <ImGui/Files/imgui.h>
#include <ImGui/Files/imgui_internal.h>
#include <ImGui/Files/imgui_impl_win32.h>
#include <ImGui/Files/imgui_impl_dx11.h>

#include <ImGui/FontAwesome/FontAwesome.hpp>
#include <ImGui/FontAwesome/FontAwesomeBrands.hpp>
#include <ImGui/FontAwesome/RawAwesome6.hpp>

#include <Security/xorstr.hpp>
#include <json.hpp>
#include <curl/curl.h>
#include <Globals.hpp>
#include <Core/Config.hpp>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "Normaliz.lib")
#pragma comment(lib, "Crypt32.lib")
#pragma comment(lib, "Wldap32.lib")
#pragma comment(lib, "libcurl.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DX11.lib")
#pragma comment(lib, "dwmapi.lib")

#pragma warning(disable: 4996)

namespace Core { }
using namespace Core;
