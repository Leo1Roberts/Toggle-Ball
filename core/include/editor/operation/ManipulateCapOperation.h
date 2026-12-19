#ifndef MANIPULATE_CAP_OPERATION_H
#define MANIPULATE_CAP_OPERATION_H

#include "Operation.h"
#include "editor/EditorContext.h"
#include "editor/EditorScene.h"


struct CapInfo {
	int obstacleIndex;
	bool leftCap;
};


class ManipulateCapOperation : public Operation {
	friend class DrawOperation;
	friend class ManipulateCapsOperation;

public:
	ManipulateCapOperation(
			const EditorContext& ctx, TriggerType trigger, glm::vec2 initialPlanarPosition, int obstacleIndex,
			bool leftCap, std::optional<float> fixedTangentAngle,
			const std::vector<EntityReference>& snappingExcludedEntities, bool owned = false);

	void cancel() const final { ctx.scene.cancelLevelChange(); }
	void commit() const final { ctx.scene.commitLevelChange(); }

	[[nodiscard]] std::vector<BindingHint> getBindingHints() const override;
	void addGizmos(GizmoRenderer& gizmoRenderer) const override;

protected:
	[[nodiscard]] OperationResponse doProcessEvent(const Event& event) override;

	void applyOperation() override;

private:
	struct Restriction {
		struct Line {
			glm::vec2 point;
			float angle;
		};

		bool impossible = false;
		std::optional<Line> line = std::nullopt;
	};

	[[nodiscard]] Restriction getRestriction(const SnapResult& targetPoint) const;

	void applyOperationWithSnapResult(const SnapResult& providedSnapResult, bool overrideRawPosition = false);

	void applyModifiers(byte mods) final {
		preserveShape = mods & MOD_SHIFT;
		symmetrical = preserveShape && mods & MOD_CTRL; // TODO: support manipulating both caps in all cases
		useSnappedTangent = mods & MOD_ALT;
	}
	bool symmetrical = false;
	bool preserveShape = false;
	bool useSnappedTangent = false;

	int obstacleIndex;
	EditorObstacle& obstacle;
	const ObstacleDescriptor initialDescriptor;
	const float initialAngle;
	const glm::vec2 initialPosition;
	const bool leftCap;
	const std::optional<float> fixedTangentAngle;
	const glm::vec2 fixedCapPlanarPosition;
	const glm::vec2 initialCapPlanarPosition;
	const std::vector<EntityReference> snappingExcludedEntities;
	const bool owned;

	bool currentlyLeftCap = leftCap;
	SnapResult snapResult;
	float rotationAngle = 0.f;
};

class ManipulateLeftCapOperation : public ManipulateCapOperation {
public:
	ManipulateLeftCapOperation(
			const EditorContext& ctx, TriggerType trigger, glm::vec2 initialPlanarPosition, int obstacleIndex,
			std::optional<float> fixedTangentAngle, const std::vector<EntityReference>& snappingExcludedEntities) :
		ManipulateCapOperation(
				ctx, trigger, initialPlanarPosition, obstacleIndex, true, fixedTangentAngle, snappingExcludedEntities) {
	}
};
class ManipulateRightCapOperation : public ManipulateCapOperation {
public:
	ManipulateRightCapOperation(
			const EditorContext& ctx, TriggerType trigger, glm::vec2 initialPlanarPosition, int obstacleIndex,
			std::optional<float> fixedTangentAngle, const std::vector<EntityReference>& snappingExcludedEntities) :
		ManipulateCapOperation(
				ctx, trigger, initialPlanarPosition, obstacleIndex, false, fixedTangentAngle,
				snappingExcludedEntities) {}
};


#endif // MANIPULATE_CAP_OPERATION_H
