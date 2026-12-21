SET(segfault_core_src
    core/argumentparser.h
    core/argumentparser.cpp
    core/segfault.h
    core/segfaultexception.h
    core/filearchive.h
    core/ifilemanager.h
    core/genericfilemanager.h
    core/genericfilemanager.cpp
    core/tresource.h
    core/tokenizer.cpp
    core/tokenizer.h
)

set (segfault_scene_src
    scene/scene.h
    scene/scene2d.h
    scene/scene2d.cpp
    scene/scene2dmanager.h
    scene/scene2dmanager.cpp
    scene/tmximporter.h
    scene/tmximporter.cpp
)

set( segfault_renderer_vulkan_src
    renderer/RHIVulkan.cpp
    renderer/vulkan/vulkanbuffer.cpp
    renderer/vulkan/vulkanbuffer.h
    renderer/vulkan/vulkandevice.cpp
    renderer/vulkan/vulkandevice.h
    renderer/vulkan/vulkanutils.cpp
    renderer/vulkan/vulkanutils.h
    renderer/vulkan/vulkantypes.h
)

set(segfault_renderer_src
    renderer/rendercore.h
    renderer/cubegenerator.h
    renderer/cubegenerator.cpp
    renderer/quadgenerator.h
    renderer/quadgenerator.cpp
    renderer/spheregenerator.h
    renderer/spheregenerator.cpp
    renderer/renderthread.cpp
    renderer/renderthread.h
    renderer/RHI.h
    renderer/texturemanager.cpp
    renderer/texturemanager.h
)

SET(segfault_ai_src
    ai/behavior_tree.h
    ai/behavior_tree.cpp
)

SET(segfault_application_src
    application/app.h
    application/app.cpp
)

source_group(ai              FILES ${segfault_ai_src} )
source_group(core            FILES ${segfault_core_src} )
source_group(application     FILES ${segfault_application_src} )
source_group(renderer        FILES ${segfault_renderer_src} )
source_group(renderer/vulkan FILES ${segfault_renderer_vulkan_src} )
source_group(scene           FILES ${segfault_scene_src} )

ADD_LIBRARY(segfault_runtime SHARED
    ${segfault_ai_src}    
    ${segfault_core_src}
    ${segfault_renderer_src}
    ${segfault_renderer_vulkan_src}
    ${segfault_scene_src}
    ${segfault_application_src}
)

target_link_libraries(segfault_runtime PRIVATE
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
    pugixml::shared pugixml::pugixml
    volk::volk volk::volk_headers
)

set_target_properties(segfault_runtime PROPERTIES FOLDER engine\\runtime )
