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

#pragma once

#include <bg2e/scene/Component.hpp>
#include <bg2e/plugin/ComponentRegistrar.hpp>

#include <string>
#include <algorithm>
#include <cmath>

namespace application {

class LightTrigger final : public bg2e::scene::Component {
  public:
    BG2E_COMPONENT_TYPE_NAME("LightTrigger")



    std::shared_ptr<Component> clone() const override;
    std::shared_ptr<bg2e::json::JsonNode> serialize(
        const std::filesystem::path& path) override;
    std::shared_ptr<bg2e::json::JsonNode> serializeReferences(
        const std::filesystem::path& path) override;
    void deserialize(std::shared_ptr<bg2e::json::JsonNode> data,
        const std::filesystem::path&) override;

    void onTriggerEnter(std::weak_ptr<bg2e::scene::Node>,
        std::weak_ptr<bg2e::scene::Node>) override;
    void onTriggerExit(std::weak_ptr<bg2e::scene::Node>,
        std::weak_ptr<bg2e::scene::Node>) override;
    void simulationStarted() override;

    const std::string & target() const { return _target; }
    void setTarget(const std::string& value) { _target = value; }
    bool active() const { return _active; }
    void setActive(bool value) { _active = value; }
    float intensity() const { return _intensity; }
    void setIntensity(float value)
    {
        _intensity = std::isfinite(value)
            ? std::clamp(value, 0.0f, 100.0f)
            : _intensity;
    }

protected:
    std::string _target;
    bool _active = true;
    float _intensity = 30.0f;

    void switchLight(bool on);
};

void registerLightTrigger(bg2e::plugin::ComponentRegistrar& registrar);

} // namespace application
