#include "pch.h"
#include "Nvngx_DllProxy.h"
#include <misc/CustomProviders.h>

void Nvngx_DllProxy::QueryReportedParameters()
{
    auto populate = _DLSSG_D3D12_PopulateParameters_Impl != nullptr
                        ? _DLSSG_D3D12_PopulateParameters_Impl
                        : (PFN_D3D12_PopulateParameters_Impl) _DLSSG_VULKAN_PopulateParameters_Impl;
    NVNGX_Parameters params(API::DX12, false);

    if (populate == nullptr || populate(&params) != NVSDK_NGX_Result_Success)
        return;

    int countMax = 0;
    if (params.Get("DLSSG.MultiFrameCountMax", &countMax) == NVSDK_NGX_Result_Success && countMax > 0)
        reportedMaxFakeFrames = countMax;

    params.Get("FrameGeneration.Available", &reportedAvailable);

    if (params.Get("FrameInterpolation.GhostbusterVersionMajor", &antighostingVersion.major) ==
        NVSDK_NGX_Result_Success)
    {
        params.Get("FrameInterpolation.GhostbusterVersionMinor", &antighostingVersion.minor);
    }
}

void Nvngx_DllProxy::LoadFromCustomExports(const CustomProviders::Exports& exports)
{
    dll = exports.dll;

    _DLSSG_D3D12_Init = (PFN_D3D12_Init) exports("NVSDK_NGX_D3D12_Init");
    _DLSSG_D3D12_Init_Ext = (PFN_D3D12_Init_Ext) exports("NVSDK_NGX_D3D12_Init_Ext");
    _DLSSG_D3D12_Shutdown = (PFN_D3D12_Shutdown) exports("NVSDK_NGX_D3D12_Shutdown");
    _DLSSG_D3D12_Shutdown1 = (PFN_D3D12_Shutdown1) exports("NVSDK_NGX_D3D12_Shutdown1");
    _DLSSG_D3D12_GetScratchBufferSize =
        (PFN_D3D12_GetScratchBufferSize) exports("NVSDK_NGX_D3D12_GetScratchBufferSize");
    _DLSSG_D3D12_CreateFeature = (PFN_D3D12_CreateFeature) exports("NVSDK_NGX_D3D12_CreateFeature");
    _DLSSG_D3D12_ReleaseFeature = (PFN_D3D12_ReleaseFeature) exports("NVSDK_NGX_D3D12_ReleaseFeature");
    _DLSSG_D3D12_GetFeatureRequirements =
        (PFN_D3D12_GetFeatureRequirements) exports("NVSDK_NGX_D3D12_GetFeatureRequirements");
    _DLSSG_D3D12_EvaluateFeature = (PFN_D3D12_EvaluateFeature) exports("NVSDK_NGX_D3D12_EvaluateFeature");
    _DLSSG_D3D12_PopulateParameters_Impl =
        (PFN_D3D12_PopulateParameters_Impl) exports("NVSDK_NGX_D3D12_PopulateParameters_Impl");

    _DLSSG_VULKAN_Init = (PFN_VULKAN_Init) exports("NVSDK_NGX_VULKAN_Init");
    _DLSSG_VULKAN_Init_Ext = (PFN_VULKAN_Init_Ext) exports("NVSDK_NGX_VULKAN_Init_Ext");
    _DLSSG_VULKAN_Init_Ext2 = (PFN_VULKAN_Init_Ext2) exports("NVSDK_NGX_VULKAN_Init_Ext2");
    _DLSSG_VULKAN_Shutdown = (PFN_VULKAN_Shutdown) exports("NVSDK_NGX_VULKAN_Shutdown");
    _DLSSG_VULKAN_Shutdown1 = (PFN_VULKAN_Shutdown1) exports("NVSDK_NGX_VULKAN_Shutdown1");
    _DLSSG_VULKAN_GetScratchBufferSize =
        (PFN_VULKAN_GetScratchBufferSize) exports("NVSDK_NGX_VULKAN_GetScratchBufferSize");
    _DLSSG_VULKAN_CreateFeature = (PFN_VULKAN_CreateFeature) exports("NVSDK_NGX_VULKAN_CreateFeature");
    _DLSSG_VULKAN_CreateFeature1 = (PFN_VULKAN_CreateFeature1) exports("NVSDK_NGX_VULKAN_CreateFeature1");
    _DLSSG_VULKAN_ReleaseFeature = (PFN_VULKAN_ReleaseFeature) exports("NVSDK_NGX_VULKAN_ReleaseFeature");
    _DLSSG_VULKAN_GetFeatureRequirements =
        (PFN_VULKAN_GetFeatureRequirements) exports("NVSDK_NGX_VULKAN_GetFeatureRequirements");
    _DLSSG_VULKAN_EvaluateFeature = (PFN_VULKAN_EvaluateFeature) exports("NVSDK_NGX_VULKAN_EvaluateFeature");
    _DLSSG_VULKAN_PopulateParameters_Impl =
        (PFN_VULKAN_PopulateParameters_Impl) exports("NVSDK_NGX_VULKAN_PopulateParameters_Impl");
}

void Nvngx_DllProxy::ClearExports()
{
    _DLSSG_D3D12_Init = nullptr;
    _DLSSG_D3D12_Init_Ext = nullptr;
    _DLSSG_D3D12_Shutdown = nullptr;
    _DLSSG_D3D12_Shutdown1 = nullptr;
    _DLSSG_D3D12_GetScratchBufferSize = nullptr;
    _DLSSG_D3D12_CreateFeature = nullptr;
    _DLSSG_D3D12_ReleaseFeature = nullptr;
    _DLSSG_D3D12_GetFeatureRequirements = nullptr;
    _DLSSG_D3D12_EvaluateFeature = nullptr;
    _DLSSG_D3D12_PopulateParameters_Impl = nullptr;

    _DLSSG_VULKAN_Init = nullptr;
    _DLSSG_VULKAN_Init_Ext = nullptr;
    _DLSSG_VULKAN_Init_Ext2 = nullptr;
    _DLSSG_VULKAN_Shutdown = nullptr;
    _DLSSG_VULKAN_Shutdown1 = nullptr;
    _DLSSG_VULKAN_GetScratchBufferSize = nullptr;
    _DLSSG_VULKAN_CreateFeature = nullptr;
    _DLSSG_VULKAN_CreateFeature1 = nullptr;
    _DLSSG_VULKAN_ReleaseFeature = nullptr;
    _DLSSG_VULKAN_GetFeatureRequirements = nullptr;
    _DLSSG_VULKAN_EvaluateFeature = nullptr;
    _DLSSG_VULKAN_PopulateParameters_Impl = nullptr;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_Init(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
                                            ID3D12Device* InDevice, const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                            NVSDK_NGX_Version InSDKVersion)
{
    if (isDx12Available())
        return _DLSSG_D3D12_Init(InApplicationId, InApplicationDataPath, InDevice, InFeatureInfo, InSDKVersion);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_Init_Ext(unsigned long long InApplicationId,
                                                const wchar_t* InApplicationDataPath, ID3D12Device* InDevice,
                                                NVSDK_NGX_Version InSDKVersion,
                                                const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo)
{
    if (isDx12Available())
        return _DLSSG_D3D12_Init_Ext(InApplicationId, InApplicationDataPath, InDevice, InSDKVersion, InFeatureInfo);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_Shutdown()
{
    if (isDx12Available())
        return _DLSSG_D3D12_Shutdown();
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_Shutdown1(ID3D12Device* InDevice)
{
    if (isDx12Available())
        return _DLSSG_D3D12_Shutdown1(InDevice);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_GetScratchBufferSize(NVSDK_NGX_Feature InFeatureId,
                                                            const NVSDK_NGX_Parameter* InParameters,
                                                            size_t* OutSizeInBytes)
{
    if (isDx12Available())
        return _DLSSG_D3D12_GetScratchBufferSize(InFeatureId, InParameters, OutSizeInBytes);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_CreateFeature(ID3D12GraphicsCommandList* InCmdList,
                                                     NVSDK_NGX_Feature InFeatureID, NVSDK_NGX_Parameter* InParameters,
                                                     NVSDK_NGX_Handle** OutHandle)
{
    if (isDx12Available())
    {
        return _DLSSG_D3D12_CreateFeature(InCmdList, InFeatureID, InParameters, OutHandle);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_ReleaseFeature(NVSDK_NGX_Handle* InHandle)
{
    if (isDx12Available())
    {
        return _DLSSG_D3D12_ReleaseFeature(InHandle);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result
Nvngx_DllProxy::D3D12_GetFeatureRequirements(IDXGIAdapter* Adapter,
                                             const NVSDK_NGX_FeatureDiscoveryInfo* FeatureDiscoveryInfo,
                                             NVSDK_NGX_FeatureRequirement* OutSupported)
{
    if (isDx12Available())
        return _DLSSG_D3D12_GetFeatureRequirements(Adapter, FeatureDiscoveryInfo, OutSupported);
    return NVSDK_NGX_Result_Fail;
}

static bool CreateBufferResource(ID3D12Device* device, ID3D12Resource* source, D3D12_RESOURCE_STATES initialState,
                                 ID3D12Resource** target)
{
    if (device == nullptr || source == nullptr)
        return false;

    auto inDesc = source->GetDesc();

    if (*target != nullptr)
    {
        auto bufDesc = (*target)->GetDesc();

        if (bufDesc.Width != inDesc.Width || bufDesc.Height != inDesc.Height || bufDesc.Format != inDesc.Format ||
            bufDesc.Flags != inDesc.Flags)
        {
            (*target)->Release();
            (*target) = nullptr;
        }
        else
        {
            return true;
        }
    }

    D3D12_HEAP_PROPERTIES heapProperties;
    D3D12_HEAP_FLAGS heapFlags;

    HRESULT hr = source->GetHeapProperties(&heapProperties, &heapFlags);

    if (hr != S_OK)
    {
        LOG_ERROR("GetHeapProperties result: {:X}", (UINT64) hr);
        return false;
    }

    hr = device->CreateCommittedResource(&heapProperties, D3D12_HEAP_FLAG_NONE, &inDesc, initialState, nullptr,
                                         IID_PPV_ARGS(target));

    if (hr != S_OK)
    {
        LOG_ERROR("CreateCommittedResource result: {:X}", (UINT64) hr);
        return false;
    }

    LOG_DEBUG("Created new one: {}x{}", inDesc.Width, inDesc.Height);

    return true;
}

static void ResourceBarrier(ID3D12GraphicsCommandList* cmdList, ID3D12Resource* resource,
                            D3D12_RESOURCE_STATES beforeState, D3D12_RESOURCE_STATES afterState)
{
    if (beforeState == afterState)
        return;

    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = resource;
    barrier.Transition.StateBefore = beforeState;
    barrier.Transition.StateAfter = afterState;
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    cmdList->ResourceBarrier(1, &barrier);
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_EvaluateFeature(ID3D12GraphicsCommandList* InCmdList,
                                                       const NVSDK_NGX_Handle* InFeatureHandle,
                                                       NVSDK_NGX_Parameter* InParameters,
                                                       PFN_NVSDK_NGX_ProgressCallback InCallback)
{
    if (isDx12Available())
    {
        // Make a copy of the depth going to the frame generator
        // Fixes an issue with the depth being corrupted on AMD under Windows
        ID3D12Resource* dlssgDepth = nullptr;

        if (Config::Instance()->NvngxFGMakeDepthCopy.value_or_default())
            InParameters->Get("DLSSG.Depth", &dlssgDepth);

        if (dlssgDepth)
        {
            static size_t count = 0;
            const size_t index = count % 2;

            // Nukem's is expecting D3D12_RESOURCE_STATE_COPY_DEST
            CreateBufferResource(State::Instance().currentD3D12Device, dlssgDepth, D3D12_RESOURCE_STATE_COPY_DEST,
                                 &depthCopy[index]);

            if (depthCopy[index])
            {
                ResourceBarrier(InCmdList, dlssgDepth, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE,
                                D3D12_RESOURCE_STATE_COPY_SOURCE);

                InCmdList->CopyResource(depthCopy[index], dlssgDepth);

                ResourceBarrier(InCmdList, dlssgDepth, D3D12_RESOURCE_STATE_COPY_SOURCE,
                                D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);

                // cast to make sure it's void*, otherwise dlssg cries
                InParameters->Set("DLSSG.Depth", (void*) depthCopy[index]);
            }

            count++;
        }

        bool showDebug = Config::Instance()->NvngxFGShowDebug.value_or_default();
        uint32_t flags = Config::Instance()->NvngxFGDispatchFlags.value_or_default();

        InParameters->Set("DLSSG.ShowDebug", showDebug);
        InParameters->Set("DLSSG.DispatchFlags", flags);

        const auto result = _DLSSG_D3D12_EvaluateFeature(InCmdList, InFeatureHandle, InParameters, InCallback);
        static thread_local int lastCount = -1;
        static thread_local NVSDK_NGX_Result lastResult = NVSDK_NGX_Result_Fail;
        int count = 0;
        InParameters->Get("DLSSG.MultiFrameCount", &count);
        if (count != lastCount || result != lastResult)
        {
            LOG_INFO("DLSSG replacement evaluate: generatedFrames={} result={:X}", count, static_cast<unsigned>(result));
            lastCount = count;
            lastResult = result;
        }
        return result;
    }

    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::D3D12_PopulateParameters_Impl(NVSDK_NGX_Parameter* InParameters)
{
    if (isDx12Available())
        return _DLSSG_D3D12_PopulateParameters_Impl(InParameters);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_Init(unsigned long long InApplicationId, const wchar_t* InApplicationDataPath,
                                             VkInstance InInstance, VkPhysicalDevice InPD, VkDevice InDevice,
                                             PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
                                             const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo,
                                             NVSDK_NGX_Version InSDKVersion)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_Init(InApplicationId, InApplicationDataPath, InInstance, InPD, InDevice, InGIPA, InGDPA,
                                  InFeatureInfo, InSDKVersion);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_Init_Ext(unsigned long long InApplicationId,
                                                 const wchar_t* InApplicationDataPath, VkInstance InInstance,
                                                 VkPhysicalDevice InPD, VkDevice InDevice,
                                                 NVSDK_NGX_Version InSDKVersion,
                                                 const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_Init_Ext(InApplicationId, InApplicationDataPath, InInstance, InPD, InDevice, InSDKVersion,
                                      InFeatureInfo);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_Init_Ext2(unsigned long long InApplicationId,
                                                  const wchar_t* InApplicationDataPath, VkInstance InInstance,
                                                  VkPhysicalDevice InPD, VkDevice InDevice,
                                                  PFN_vkGetInstanceProcAddr InGIPA, PFN_vkGetDeviceProcAddr InGDPA,
                                                  NVSDK_NGX_Version InSDKVersion,
                                                  const NVSDK_NGX_FeatureCommonInfo* InFeatureInfo)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_Init_Ext2(InApplicationId, InApplicationDataPath, InInstance, InPD, InDevice, InGIPA,
                                       InGDPA, InSDKVersion, InFeatureInfo);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_Shutdown()
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_Shutdown();
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_Shutdown1(VkDevice InDevice)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_Shutdown1(InDevice);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_GetScratchBufferSize(NVSDK_NGX_Feature InFeatureId,
                                                             const NVSDK_NGX_Parameter* InParameters,
                                                             size_t* OutSizeInBytes)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_GetScratchBufferSize(InFeatureId, InParameters, OutSizeInBytes);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_CreateFeature(VkCommandBuffer InCmdBuffer, NVSDK_NGX_Feature InFeatureID,
                                                      NVSDK_NGX_Parameter* InParameters, NVSDK_NGX_Handle** OutHandle)
{
    if (isVulkanAvailable())
    {
        return _DLSSG_VULKAN_CreateFeature(InCmdBuffer, InFeatureID, InParameters, OutHandle);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_CreateFeature1(VkDevice InDevice, VkCommandBuffer InCmdList,
                                                       NVSDK_NGX_Feature InFeatureID, NVSDK_NGX_Parameter* InParameters,
                                                       NVSDK_NGX_Handle** OutHandle)
{
    if (isVulkanAvailable())
    {
        return _DLSSG_VULKAN_CreateFeature1(InDevice, InCmdList, InFeatureID, InParameters, OutHandle);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_ReleaseFeature(NVSDK_NGX_Handle* InHandle)
{
    if (isVulkanAvailable())
    {
        return _DLSSG_VULKAN_ReleaseFeature(InHandle);
    }
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result
Nvngx_DllProxy::VULKAN_GetFeatureRequirements(const VkInstance Instance, const VkPhysicalDevice PhysicalDevice,
                                              const NVSDK_NGX_FeatureDiscoveryInfo* FeatureDiscoveryInfo,
                                              NVSDK_NGX_FeatureRequirement* OutSupported)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_GetFeatureRequirements(Instance, PhysicalDevice, FeatureDiscoveryInfo, OutSupported);
    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_EvaluateFeature(VkCommandBuffer InCmdList,
                                                        const NVSDK_NGX_Handle* InFeatureHandle,
                                                        NVSDK_NGX_Parameter* InParameters,
                                                        PFN_NVSDK_NGX_ProgressCallback InCallback)
{
    if (isVulkanAvailable())
    {
        return _DLSSG_VULKAN_EvaluateFeature(InCmdList, InFeatureHandle, InParameters, InCallback);
    }

    return NVSDK_NGX_Result_Fail;
}

NVSDK_NGX_Result Nvngx_DllProxy::VULKAN_PopulateParameters_Impl(NVSDK_NGX_Parameter* InParameters)
{
    if (isVulkanAvailable())
        return _DLSSG_VULKAN_PopulateParameters_Impl(InParameters);
    return NVSDK_NGX_Result_Fail;
}
