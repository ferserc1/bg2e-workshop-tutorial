
#include <NodeDespawn.hpp>
#include <bg2e/scene/Node.hpp>
#include <bg2e/base/Log.hpp>
#include <bg2e/reflection/Builder.hpp>

namespace application
{

using bg2e::scene::Node;

float NodeDespawn::despawnDelay() const
{
    return _despawnDelay;
}

void NodeDespawn::setDespawnDelay(float seconds)
{
    if (std::isfinite(seconds) && seconds >= 0.0f)
    {
        _despawnDelay = seconds;
        _remaining = _despawnDelay;
    }
}

std::shared_ptr<bg2e::scene::Component> NodeDespawn::clone() const
{
    auto copy = std::make_shared<NodeDespawn>();
    copy->setDespawnDelay(_despawnDelay);
    copy->setPriority(priority());
    copy->setIgnoreSerialization(ignoreSerialization());
    return copy;
}

std::shared_ptr<bg2e::json::JsonNode> NodeDespawn::serialize(const std::filesystem::path& path)
{
    auto data = Component::serialize(path);
    data->objectValue()["despawnDelay"] = bg2e::json::JSON(_despawnDelay);
    return data;
}

std::shared_ptr<bg2e::json::JsonNode> NodeDespawn::serializeReferences(const std::filesystem::path& path)
{
    return serialize(path);
}

void NodeDespawn::deserialize(std::shared_ptr<bg2e::json::JsonNode> data, const std::filesystem::path&)
{
    deserializeCommon(data);
    bg2e::json::ObjectReader reader(data);
    setDespawnDelay(reader.getNumber("despawnDelay").value_or(5.0f));
}

void NodeDespawn::simulationUpdate(float delta)
{
    _remaining -= delta;
    if (_remaining <= 0.0f)
    {
        ownerNode()->despawn([](Node* removed)
        {
            bg2e_log_info << "Removed " << removed->name() << bg2e_log_end;
        });
    }
}

void registerNodeDespawn(bg2e::plugin::ComponentRegistrar& registrar)
{
    bg2e::reflection::TypeInfoBuilder<NodeDespawn> despawner(NodeDespawn::staticTypeName());
    despawner.displayName("Node Despawn");
    despawner.property("despawnDelay", &NodeDespawn::despawnDelay, &NodeDespawn::setDespawnDelay)
        .displayName("Despawn delay (s)").min(0.0);
    if (registrar.registerEditableComponent<NodeDespawn>(despawner.build()) ==
        bg2e::plugin::ComponentRegistrar::Result::Registered)
    {
        registrar.declareNoFileDependencies(NodeDespawn::staticTypeName());
    }
}

}