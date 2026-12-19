#ifndef EDITOR_CONTEXT_H
#define EDITOR_CONTEXT_H

#include "EditorScene.h"


#include <functional>
#include <optional>
#include <glm/glm.hpp>

struct EntityReference;
class EditorObstacle;
class Camera;
struct EditorQuickSettings;
class EditorScene;


struct EditorQuickSettings {
	bool snap = true;
	struct {
		bool bothStates = false;
		bool individually = false;
	} transform;
	struct {
		bool alignWithTangent = true;
	} shape;
};

enum class SnapType { None, Cap, Spine };
struct SnapResult {
	glm::vec2 value;
	SnapType type = SnapType::None;
	std::optional<float> angle = std::nullopt;
	EntityReference entity = {};
};

struct EditorContext {
	EditorContext(
			EditorScene& scene, const Camera& camera, const EditorQuickSettings& quickSettings,
			const float& uiToWorldScale) :
		scene(scene), camera(camera), quickSettings(quickSettings), uiToWorldScale(uiToWorldScale) {}

	[[nodiscard]] std::optional<int> getTopObstacleIndex(
			const std::function<bool(const EditorObstacle&)>& includePredicate, bool prioritiseSelected = false) const;
	[[nodiscard]] std::optional<int>
	getPointedObstacleIndex(glm::vec2 pointerPlanarPosition, bool prioritiseSelected = false) const;

	[[nodiscard]] std::vector<int>
	getPointedObstacleIndices(glm::vec2 pointerPlanarPosition, const std::vector<int>& excludedObstacleIndices) const;

	[[nodiscard]] SnapResult snapPoint(glm::vec2 point, const std::vector<EntityReference>& excludedEntities) const;
	[[nodiscard]] SnapResult snapPointRestrictedToLine(
			glm::vec2 point, const std::vector<EntityReference>& excludedEntities, glm::vec2 pointOnLine,
			float lineAngle) const;
	[[nodiscard]] SnapResult snapPointRestrictedToCircle(
			glm::vec2 point, const std::vector<EntityReference>& excludedEntities, glm::vec2 circleCentre,
			float circleRadius) const;

	EditorScene& scene;
	const Camera& camera;
	const EditorQuickSettings& quickSettings;
	const float& uiToWorldScale;

private:
	[[nodiscard]] SnapResult snapPointRestrictedToShape(
			glm::vec2 point, const std::vector<EntityReference>& excludedEntities,
			const std::function<std::vector<glm::vec2>(const EditorObstacle&)>& getPointsOnShape) const;
};


#endif // EDITOR_CONTEXT_H
