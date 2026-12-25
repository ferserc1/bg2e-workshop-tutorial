#pragma once

#include <bg2e/plugin/ComponentRegistrar.hpp>
#include <bg2e/scene/Component.hpp>
#include <bg2e/scene/DrawableRenderComponent.hpp>
#include <filesystem>
#include <memory>
#include <string>

namespace application {

using bg2e::scene::Node;

class BallLauncher final : public bg2e::scene::Component {
  public:
    BG2E_COMPONENT_TYPE_NAME("workshop.BallLauncher")

    std::string prefab() const { return _prefab; }
    void setPrefab(std::string value) { _prefab = std::move(value); }

    float initialSpeed() const { return _initialSpeed; }
    void setInitialSpeed(float value)
    {
        if (std::isfinite(value) && value >= 0.0f)
        {
            _initialSpeed = value;
        }
    }

    float despawnDelay() const { return _despawnDelay; }
    void setDespawnDelay(float delay) { _despawnDelay = delay; }

    std::shared_ptr<Component> clone() const override;
    std::shared_ptr<bg2e::json::JsonNode> serialize(const std::filesystem::path& path) override;
    std::shared_ptr<bg2e::json::JsonNode> serializeReferences(const std::filesystem::path& path) override;
    void deserialize(std::shared_ptr<bg2e::json::JsonNode> data, const std::filesystem::path&) override;

    void onTriggerEnter(std::weak_ptr<Node>, std::weak_ptr<Node>) override;

  private:

    std::string _prefab;
    float _initialSpeed = 5.0f;
    float _despawnDelay = 10.0f;
};

void registerBallLauncher(bg2e::plugin::ComponentRegistrar& registrar);

} // namespace workshop