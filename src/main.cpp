#include <print>

#define VK_NO_PROTOTYPES
#define VULKAN_HPP_NO_CONSTRUCTORS
#define VULKAN_HPP_NO_SMART_HANDLE
#include <vulkan/vulkan.hpp>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_vulkan.h>

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE

namespace
{
	void Demo() noexcept
	{
		SDL_Init(SDL_INIT_VIDEO);
		SDL_Window* pWindow{SDL_CreateWindow("Demo", 800, 600, SDL_WINDOW_VULKAN)};

		uint32_t sdlExtensionCount{};
		const char* const* ppSdlExtensions{SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount)};

		VULKAN_HPP_DEFAULT_DISPATCHER.init(
			reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr()));
		constexpr vk::ApplicationInfo AppInfo{.apiVersion = vk::ApiVersion13};
		const vk::InstanceCreateInfo instanceCreateInfo{
			.pApplicationInfo = &AppInfo,
			.enabledExtensionCount = sdlExtensionCount,
			.ppEnabledExtensionNames = ppSdlExtensions
		};
		const vk::Instance instance{vk::createInstance(instanceCreateInfo)};

		for (;;)
		{
			SDL_Event event{};
			while (SDL_PollEvent(&event))
			{
				if (event.type == SDL_EVENT_QUIT)
				{
					SDL_DestroyWindow(pWindow);
					SDL_Quit();
					return;
				}
			}
		}
	}
} // namespace

int main()
{
	Demo();
}
