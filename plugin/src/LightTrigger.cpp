/*
 *    business grade graphic engine (bg2 engine)
 *    Copyright (C) 2026  Fernando Serrano Carpena
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation, either version 3 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 *
 *    You should have received a copy of the GNU General Public License
 *    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <LightTrigger.hpp>
#include <bg2e/reflection/Builder.hpp>
#include <bg2e/scene/FirstPersonControllerComponent.hpp>
#include <bg2e/scene/Scene.hpp>

namespace application {

bool isPlayer(std::weak_ptr<bg2e::scene::Node> node)
{
    auto ptr = node.lock();
    return ptr->getComponent<bg2e::scene::FirstPersonControllerComponent>() != nullptr;
}

std::shared_ptr<bg2e::scene::Component> LightTrigger::clone() const
{
    auto copy = std::make_shared<LightTrigger>();
    copy->_target = _target;
    copy->_active = _active;
    copy->_intensity = _intensity;
    copy->setPriority(priority());
    copy->setIgnoreSerialization(ignoreSerialization());
    return copy;
}

std::shared_ptr<bg2e::json::JsonNode> LightTrigger::serialize(
    const std::filesystem::path& path)
{
    using namespace bg2e::json;
    auto data = Component::serialize(path);
    auto & obj = data->objectValue();
    obj["target"] = JSON(_target);
    obj["active"] = JSON(_active);
    obj["intensity"] = JSON(_intensity);
    return data;
}

std::shared_ptr<bg2e::json::JsonNode> LightTrigger::serializeReferences(
    const std::filesystem::path& path)
{
    return serialize(path);
}

void LightTrigger::deserialize(std::shared_ptr<bg2e::json::JsonNode> data,
    const std::filesystem::path&)
{
    deserializeCommon(data);
    bg2e::json::ObjectReader reader(data);
    setTarget(reader.getString("target").value_or(_target));
    setActive(reader.getBool("active").value_or(_active));
    setIntensity(reader.getNumber("intensity").value_or(_intensity));
}

void LightTrigger::onTriggerEnter(
    [[maybe_unused]] std::weak_ptr<bg2e::scene::Node> thisNode,
    std::weak_ptr<bg2e::scene::Node> otherNode
) {
    if (isPlayer(otherNode))
    {
        switchLight(true);
    }
}

void LightTrigger::onTriggerExit(
    [[maybe_unused]] std::weak_ptr<bg2e::scene::Node> thisNode,
    std::weak_ptr<bg2e::scene::Node> otherNode)
{
    if (isPlayer(otherNode))
    {
        switchLight(false);
    }
}

void LightTrigger::simulationStarted()
{
    switchLight(false);
}

void LightTrigger::switchLight(bool on)
{
    auto * current = scene();
    auto * targetNode = current ? current->findTarget(_target) : nullptr;
    auto * lightComponent = targetNode ? targetNode->light() : nullptr;
    if (lightComponent)
    {
        lightComponent->light().setIntensity(on ? _intensity : 0);
    }
}

void registerLightTrigger(bg2e::plugin::ComponentRegistrar& registrar)
{
    bg2e::reflection::TypeInfoBuilder<LightTrigger> type(LightTrigger::staticTypeName());
    type.displayName("Light Trigger");
    type.property("target", &LightTrigger::target, &LightTrigger::setTarget)
        .displayName("Light Target");
    type.property("active", &LightTrigger::active, &LightTrigger::setActive)
        .displayName("Active");
    type.property("intensity", &LightTrigger::intensity, &LightTrigger::setIntensity)
        .displayName("Intensity");

    if (registrar.registerEditableComponent<LightTrigger>(type.build()) == bg2e::plugin::ComponentRegistrar::Result::Registered)
    {
        registrar.declareNoFileDependencies(LightTrigger::staticTypeName());
    }
}

} // namespace application
