#pragma once

#include <bg2e/plugin/ComponentRegistrar.hpp>

namespace application
{
    
class NodeDespawn final : public bg2e::scene::Component {
public:
    BG2E_COMPONENT_TYPE_NAME("workshop.NodeDespawn")
    
    float despawnDelay() const;
    void setDespawnDelay(float seconds);

    std::shared_ptr<Component> clone() const override;
    std::shared_ptr<bg2e::json::JsonNode> serialize(const std::filesystem::path& path) override;
    std::shared_ptr<bg2e::json::JsonNode> serializeReferences(const std::filesystem::path& path) override;
    void deserialize(std::shared_ptr<bg2e::json::JsonNode> data, const std::filesystem::path&) override;

    void simulationUpdate(float delta) override;

private:
    float _despawnDelay = 5.0f;
    float _remaining = 0.0f;
};
    
void registerNodeDespawn(bg2e::plugin::ComponentRegistrar& registrar);
    
}