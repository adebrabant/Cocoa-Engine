find_package(glfw3 3.4 REQUIRED)
find_package(GLEW REQUIRED)
find_package(Threads REQUIRED)
find_package(Freetype REQUIRED)

set(COCOA_PUBLIC_HEADERS
    include/Core/Application.hpp
    include/Core/Color.hpp

    include/Utilities/Memory.hpp
    include/Utilities/Threading.hpp

    include/Platforms/Window.hpp
    include/Platforms/WindowProperties.hpp
    include/Platforms/FramebufferResizeEvent.hpp

    include/Graphics/Renderer2D.hpp
    include/Graphics/GraphicsDevice.hpp
    include/Graphics/TextureSpec.hpp
    include/Graphics/BufferLayout.hpp
    include/Graphics/BufferElement.hpp
    include/Graphics/IndexBuffer.hpp
    include/Graphics/Shader.hpp
    include/Graphics/Texture2D.hpp
    include/Graphics/VertexArray.hpp
    include/Graphics/VertexBuffer.hpp
    include/Graphics/TextureManager.hpp
    include/Graphics/ShaderManager.hpp
    include/Graphics/MaterialManager.hpp
    include/Graphics/Material.hpp
    include/Graphics/Sprite.hpp
    include/Graphics/SpriteManager.hpp
    include/Graphics/GraphicsHandles.hpp
    include/Graphics/OrthographicProjection.hpp
    include/Graphics/Viewport.hpp
    include/Graphics/QuadBatch.hpp
    include/Graphics/RenderStatistics.hpp
    include/Graphics/BlendMode.hpp
    include/Graphics/SortLayer.hpp
    include/Graphics/Framebuffer.hpp
    include/Graphics/CircleBatch.hpp
    include/Graphics/LineBatch.hpp
    include/Graphics/FontAtlas.hpp
    include/Graphics/FontAtlasManager.hpp

    include/Assets/AssetManager.hpp
    include/Assets/AssetLoader.hpp
    include/Assets/AssetPathProvider.hpp
    include/Assets/Image.hpp
    include/Assets/ShaderSource.hpp
    include/Assets/AssetDatabase.hpp
    include/Assets/JsonAssetDatabase.hpp
    include/Assets/ResourceLoader.hpp
    include/Assets/AssetSource.hpp
    include/Assets/FilesystemAssetSource.hpp
    include/Assets/Font.hpp

    include/Math/Vector2f.hpp
    include/Math/Vector3f.hpp
    include/Math/Vector4f.hpp
    include/Math/Matrix2f.hpp
    include/Math/Matrix3f.hpp
    include/Math/Matrix4f.hpp

    include/Scenes/SceneManager.hpp
    include/Scenes/Scene.hpp
    include/Scenes/ECS/World.hpp
    include/Scenes/ECS/Entity.hpp
    include/Scenes/ECS/ComponentType.hpp
    include/Scenes/ECS/ComponentStorage.hpp
    include/Scenes/ECS/View.hpp
    include/Scenes/Systems/System.hpp
    include/Scenes/Components/TransformComponent.hpp
    include/Scenes/Components/CameraComponent.hpp
    include/Scenes/Components/VelocityComponent.hpp
    include/Scenes/Components/CollisionComponent.hpp
    include/Scenes/Components/SpriteComponent.hpp
    include/Scenes/Components/QuadComponent.hpp
    include/Scenes/Components/ProjectionComponent.hpp
    include/Scenes/Components/ColorQuadComponent.hpp
    include/Scenes/Components/CircleComponent.hpp
    include/Scenes/Components/LineComponent.hpp
    include/Scenes/Components/TextComponent.hpp

    include/Scenes/Systems/CameraSystem.hpp
    include/Scenes/Systems/MovementSystem.hpp
    include/Scenes/Systems/CollisionSystem.hpp
    include/Scenes/Systems/Render2DSystem.hpp

    include/Chronos/FrameClock.hpp

    include/Inputs/InputHandler.hpp

    include/Events/EventBus.hpp
    include/Graphics/TextBatch.hpp
)

set(COCOA_PRIVATE_SOURCES
    src/Core/Application.cpp

    src/Utilities/Threading.cpp

    src/Platforms/GLFW/GLFWWindow.hpp
    src/Platforms/GLFW/GLFWWindow.cpp

    src/Graphics/Renderer2D.cpp
    src/Graphics/TextureSpec.cpp
    src/Graphics/BufferLayout.cpp
    src/Graphics/OpenGL/OpenGLContext.hpp
    src/Graphics/OpenGL/OpenGLContext.cpp
    src/Graphics/OpenGL/OpenGLGraphicsDevice.hpp
    src/Graphics/OpenGL/OpenGLGraphicsDevice.cpp
    src/Graphics/OpenGL/OpenGLShader.hpp
    src/Graphics/OpenGL/OpenGLShader.cpp
    src/Graphics/OpenGL/OpenGLVertexBuffer.hpp
    src/Graphics/OpenGL/OpenGLVertexBuffer.cpp
    src/Graphics/OpenGL/OpenGLVertexArray.hpp
    src/Graphics/OpenGL/OpenGLVertexArray.cpp
    src/Graphics/OpenGL/OpenGLIndexBuffer.hpp
    src/Graphics/OpenGL/OpenGLIndexBuffer.cpp
    src/Graphics/OpenGL/OpenGLTexture2D.hpp
    src/Graphics/OpenGL/OpenGLTexture2D.cpp
    src/Graphics/OpenGL/OpenGLFramebuffer.cpp
    src/Graphics/OpenGL/OpenGLFramebuffer.hpp
    src/Graphics/TextureManager.cpp
    src/Graphics/ShaderManager.cpp
    src/Graphics/MaterialManager.cpp
    src/Graphics/SpriteManager.cpp
    src/Graphics/OrthographicProjection.cpp
    src/Graphics/QuadBatch.cpp
    src/Graphics/CircleBatch.cpp
    src/Graphics/LineBatch.cpp
    src/Graphics/FontAtlasManager.cpp

    src/Assets/AssetManager.cpp
    src/Assets/AssetLoader.cpp
    src/Assets/AssetPathProvider.cpp
    src/Assets/JsonAssetDatabase.cpp
    src/Assets/ResourceLoader.cpp
    src/Assets/FilesystemAssetSource.cpp

    src/Scenes/SceneManager.cpp
    src/Scenes/Scene.cpp
    src/Scenes/ECS/World.cpp
    src/Scenes/ECS/Entity.cpp
    src/Scenes/Systems/CameraSystem.cpp
    src/Scenes/Systems/MovementSystem.cpp
    src/Scenes/Systems/CollisionSystem.cpp
    src/Scenes/Systems/Render2DSystem.cpp

    src/Chronos/FrameClock.cpp

    src/Inputs/InputHandler.cpp
    src/Graphics/TextBatch.cpp
)

set(COCOA_RESOURCES
    resources/metadata/materials.json
    resources/metadata/shaders.json
    resources/metadata/textures.json
    resources/metadata/sprites.json

    resources/shaders/sprite_default.vert
    resources/shaders/sprite_default.frag
    resources/shaders/circle_default.vert
    resources/shaders/circle_default.frag
    resources/shaders/line_default.vert
    resources/shaders/line_default.frag
    resources/shaders/text_default.vert
    resources/shaders/text_default.frag

    resources/textures/default-01.png
)

add_library(${COCOA_TARGET_NAME}
    ${COCOA_PUBLIC_HEADERS}
    ${COCOA_PRIVATE_SOURCES}
    ${COCOA_RESOURCES}
)

source_group(
    TREE ${CMAKE_CURRENT_SOURCE_DIR}/include
    PREFIX "Header Files"
    FILES ${COCOA_PUBLIC_HEADERS}
)

source_group(
    TREE ${CMAKE_CURRENT_SOURCE_DIR}/src
    PREFIX "Source Files"
    FILES ${COCOA_PRIVATE_SOURCES}
)

source_group(
    TREE ${CMAKE_CURRENT_SOURCE_DIR}/resources
    PREFIX "Resource Files"
    FILES ${COCOA_RESOURCES}
)

target_include_directories(${COCOA_TARGET_NAME}
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${COCOA_TARGET_NAME} PRIVATE
    glfw
    GLEW::GLEW
    Freetype::Freetype
)

target_link_libraries(${COCOA_TARGET_NAME} PUBLIC
    Threads::Threads
)