#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <imgui/imgui.h>
// ImGuizmo needs to be included after imgui.
#include <imgui/ImGuizmo.h>
#include <memory>
#include <string>
#include <vector>

#include "sfg_trajectory_planner/engine/core/gfx/framebuffer.hpp"
#include "sfg_trajectory_planner/engine/core/gfx/mesh.hpp"
#include "sfg_trajectory_planner/engine/core/gfx/text_font.hpp"

namespace sfg_trajectory_planner::engine::core::gfx
{
    class Camera;
    class Material;
    class Shader;
}

namespace sfg_trajectory_planner::engine::core::gfx
{
    class Renderer
    {
    public:
        Renderer(
            const Camera &camera,
            std::shared_ptr<Material> line_material,
            std::shared_ptr<Material> dot_material,
            std::shared_ptr<Material> text_material,
            std::shared_ptr<TextFont> text_font,
            glm::vec3 clear_color = glm::vec3(0.0f, 0.0f, 0.0f));

        const Camera &get_camera() const;

        void add_line(glm::vec3 start_ws, glm::vec3 end_ws, glm::vec3 color);
        void add_line(const glm::mat4 &ls_to_ws_matrix, glm::vec3 start_ls, glm::vec3 end_ls, glm::vec3 color);
        void add_dot(glm::vec3 position_ws, float radius_ss, glm::vec3 color);
        void add_dot(const glm::mat4 &ls_to_ws_matrix, glm::vec3 position_ls, float radius_ss, glm::vec3 color);
        void add_renderable(const glm::mat4 &ls_to_ws_matrix, IRenderable *renderable, Material *material);
        void add_text(
            glm::vec3 position_ws,
            const std::string &text,
            float font_size_ss = 12.0f,
            glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f),
            TextAnchor anchor = TextAnchor::TopLeft);
        void add_text(
            const glm::mat4 &ls_to_ws_matrix,
            glm::vec3 position_ls,
            const std::string &text,
            float font_size_ss = 12.0f,
            glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f),
            TextAnchor anchor = TextAnchor::TopLeft);

        bool add_gizmo(glm::mat4 &ls_to_ws_matrix, ImGuizmo::OPERATION operation, ImGuizmo::MODE mode, void *id = nullptr);
        bool add_view_gizmo(glm::mat4 &ws_to_vs_matrix, void *id = nullptr);

        GLuint render();

    private:
        struct LineVertex
        {
        public:
            static void set_vertex_attributes();

            glm::vec3 m_position;
            glm::vec3 m_color;
        };

        struct DotVertex
        {
        public:
            static void set_vertex_attributes();

            glm::vec3 m_position;
            float m_radius;
            glm::vec3 m_color;
        };

        struct TextVertex
        {
        public:
            static void set_vertex_attributes();

            glm::vec3 m_position;
            glm::vec2 m_uv;
            glm::vec3 m_color;
        };

        struct RenderRenderableRequest
        {
        public:
            glm::mat4 m_ls_to_ws_matrix;
            IRenderable *m_renderable;
            Material *m_material;
        };

        struct RenderTextRequest
        {
        public:
            TextVertex m_vertices[4];
            float m_distance_from_camera;
        };

        const Camera &m_camera;
        FrameBuffer m_framebuffer;

        // Line related resources.
        Mesh<LineVertex> m_line_mesh;
        std::shared_ptr<Material> m_line_material;

        // Dot related resources.
        Mesh<DotVertex> m_dot_mesh;
        std::shared_ptr<Material> m_dot_material;

        // Renderable related resources.
        std::vector<RenderRenderableRequest> m_render_renderable_requests;

        // Text related resources.
        std::vector<RenderTextRequest> m_render_text_requests;
        Mesh<TextVertex> m_text_mesh;
        std::shared_ptr<Material> m_text_material;
        std::shared_ptr<TextFont> m_text_font;
    };
}
