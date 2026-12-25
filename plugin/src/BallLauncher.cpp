#include <BallLauncher.hpp>
#include <bg2e/base/Log.hpp>
#include <bg2e/json/NodeReader.hpp>
#include <bg2e/plugin/ComponentRegistrar.hpp>
#include <bg2e/reflection/Builder.hpp>
#include <bg2e/scene/Node.hpp>
#include <bg2e/scene/RigidBodyComponent.hpp>
#include <bg2e/scene/FirstPersonControllerComponent.hpp>

#include <NodeDespawn.hpp>

#include <cmath>
#include <random>
#include <utility>
#include <algorithm>

namespace application {

std::shared_ptr<bg2e::scene::Component> BallLauncher::clone() const
{
    auto copy = std::make_shared<BallLauncher>();
    copy->setPrefab(_prefab);
    copy->setInitialSpeed(_initialSpeed);
    copy->setDespawnDelay(_despawnDelay);
    copy->setPriority(priority());
    copy->setIgnoreSerialization(ignoreSerialization());
    return copy;
}

std::shared_ptr<bg2e::json::JsonNode> BallLauncher::serialize(const std::filesystem::path& path)
{
    auto data = Component::serialize(path);
    data->objectValue()["prefab"] = bg2e::json::JSON(_prefab);
    data->objectValue()["initialSpeed"] = bg2e::json::JSON(_initialSpeed);
    data->objectValue()["despawnDelay"] = bg2e::json::JSON(_despawnDelay);
    return data;
}

std::shared_ptr<bg2e::json::JsonNode> BallLauncher::serializeReferences(const std::filesystem::path& path)
{
    return serialize(path);
}

void BallLauncher::deserialize(std::shared_ptr<bg2e::json::JsonNode> data, const std::filesystem::path&)
{
    deserializeCommon(data);
    bg2e::json::ObjectReader reader(data);
    setPrefab(reader.getString("prefab").value_or(""));
    setInitialSpeed(reader.getNumber("initialSpeed").value_or(5.0f));
    setDespawnDelay(reader.getNumber("despawnDelay").value_or(10.0f));
}

void BallLauncher::onTriggerEnter(std::weak_ptr<Node>, std::weak_ptr<Node> other)
{
    auto peer = other.lock();
    if (!peer->getComponent<bg2e::scene::FirstPersonControllerComponent>())
    {
        return;
    }
    auto* current = scene();
    auto* domain = physicsDomain();
    if (!domain)
    {
        bg2e_log_error << "Ball Launcher: place the ball launcher inside a physical domain node" << bg2e_log_end;
        return;
    }

    ownerNode()->spawnFromLibrary(_prefab, [&](bg2e::scene::Node& node)
    {
        auto rigidBody = node.rigidBody();
        if (!rigidBody)
        {
            bg2e_log_error << "Ball launcher: selected library ball does not contain a rigid body" << bg2e_log_end;
            return;
        }

        auto settings = rigidBody->settings();
        static thread_local std::mt19937 generator{std::random_device{}()};
        std::uniform_real_distribution<float> offset(-0.1f, 0.1f);
        const glm::vec3 direction{offset(generator), 1.0f + offset(generator), 0.0f};
        settings.linearVelocity = glm::normalize(direction) * _initialSpeed;
        rigidBody->setSettings(settings);

        // Add NodeDespawn component
        auto nodeDespanwer = new NodeDespawn();
        nodeDespanwer->setDespawnDelay(_despawnDelay);
        node.addComponent(nodeDespanwer);
    });
}



void registerBallLauncher(bg2e::plugin::ComponentRegistrar& registrar)
{
    bg2e::reflection::TypeInfoBuilder<BallLauncher> launch(BallLauncher::staticTypeName());
    launch.displayName("Ball Launcher");
    launch.property("prefab", &BallLauncher::prefab, &BallLauncher::setPrefab)
        .displayName("Prefab path");
    launch.property("initialSpeed", &BallLauncher::initialSpeed, &BallLauncher::setInitialSpeed)
        .displayName("Initial speed (m/s)").min(0.0);
    launch.property("despawnDelay", &BallLauncher::despawnDelay, &BallLauncher::setDespawnDelay)
        .displayName("Despawn delay (s)").min(0.0);
    if (registrar.registerEditableComponent<BallLauncher>(launch.build()) ==
        bg2e::plugin::ComponentRegistrar::Result::Registered)
    {
        registrar.declareNoFileDependencies(BallLauncher::staticTypeName());
    }
}

} // namespace workshop