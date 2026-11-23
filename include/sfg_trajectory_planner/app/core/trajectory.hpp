#pragma once

#include <mutex>
#include <nav2_msgs/action/follow_path.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>

#include "sfg_trajectory_planner/app/core/waypoint.hpp"
#include "sfg_trajectory_planner/engine/core/scene_object.hpp"

namespace sfg_trajectory_planner::engine::core::assets
{
    class AssetLocator;
}

namespace sfg_trajectory_planner::app::core
{
    class Trajectory : public engine::core::SceneObject
    {
    public:
        struct FollowStatus
        {
        public:
            enum class State
            {
                Idle,
                Sending,
                Following,
                Canceling,
                Succeeded,
                Canceled,
                Failed
            };

            State m_state = State::Idle;
            float m_remaining_distance = 0.0f;
            // The reason for the failure. It is empty unless 'm_state' is 'Failed'.
            std::string m_error = "";
        };

        static constexpr auto s_min_interpolation_spacing = 0.01f;

        Trajectory(engine::core::SceneObject::ConstructionKey key, const engine::core::Scene &scene, uuids::uuid uuid, const engine::core::assets::AssetLocator &asset_locator, rclcpp::Node *node);
        void serialize(engine::core::serialization::AbstractSerializer *serializer) const override;
        void deserialize(engine::core::serialization::AbstractSerializer *serializer) override;
        void render_object(engine::core::gfx::Renderer &renderer) override;

        const std::string &get_action_name() const;
        const std::string &get_frame_id() const;
        bool get_interpolate_waypoints() const;
        float get_interpolation_spacing() const;
        glm::vec3 get_color() const;
        size_t get_waypoint_count() const;
        FollowStatus get_follow_status() const;

        void set_action_name(std::string action_name);
        void set_frame_id(std::string frame_id);
        void set_interpolate_waypoints(bool interpolate_waypoints);
        void set_interpolation_spacing(float interpolation_spacing);
        void set_color(glm::vec3 color);

        bool empty() const;

        // Waypoint manipulation methods.
        void add_waypoint();
        template <typename... Args>
        void add_waypoint(Args &&...args);
        void remove_waypoint(size_t index);

        const engine::core::Transform &get_waypoint_transform_ls(size_t index) const;
        Waypoint::Constraints get_waypoint_constraints(size_t index) const;

        void set_waypoint_transform_ls(size_t index, engine::core::Transform transform_ls);
        void set_waypoint_constraints(size_t index, Waypoint::Constraints constraints);

        bool can_translate_waypoint(size_t index) const;
        bool can_rotate_waypoint(size_t index) const;
        bool can_scale_waypoint(size_t index) const;

        void follow_trajectory();
        void cancel_follow_trajectory();

    private:
        void create_follow_trajectory_client();
        void enforce_waypoint_constraints(size_t index);

        std::string m_action_name = "/follow_path";
        std::string m_frame_id = "base_link";
        bool m_interpolate_waypoints = true;
        float m_interpolation_spacing = 0.05f;
        glm::vec3 m_color = {0.0f, 1.0f, 0.0f};
        std::vector<Waypoint> m_waypoints;

        FollowStatus m_follow_status;
        // The action client's callbacks may run on another thread, so 'm_mutex' guards the status and the goal handle.
        mutable std::mutex m_mutex;

        rclcpp_action::Client<nav2_msgs::action::FollowPath>::SharedPtr m_client;
        rclcpp_action::Client<nav2_msgs::action::FollowPath>::GoalHandle::SharedPtr m_goal_handle;
        rclcpp::Node *m_node;
    };
}

#include "sfg_trajectory_planner/app/core/trajectory.tpp"