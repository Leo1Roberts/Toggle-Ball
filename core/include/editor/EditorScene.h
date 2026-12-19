#ifndef EDITOR_SCENE_H
#define EDITOR_SCENE_H

#include "EditorBall.h"
#include "editor/EditorObstacle.h"
#include "level/Level.h"
#include "utilities/Smoother.h"


enum class EntityType { None, Ball, Obstacle };
struct EntityReference {
	EntityType type = EntityType::None;
	int index = 0;

	operator bool() const { return type != EntityType::None; }

	bool operator==(const EntityReference&) const = default;
};

struct SelectionState {
	EntityReference focus;
	bool ball;
	std::vector<bool> obstacles;

	bool operator==(const SelectionState&) const = default;
};


struct SelectionUndoNode {
	SelectionUndoNode(SelectionState selectionState, const std::shared_ptr<SelectionUndoNode>& previous = nullptr) :
		selectionState(std::move(selectionState)), previous(previous) {}

	SelectionState selectionState;

	std::shared_ptr<SelectionUndoNode> previous;
	std::shared_ptr<SelectionUndoNode> next;
};

struct UndoNode {
	UndoNode(
			const LevelDescriptor& level, const std::shared_ptr<SelectionUndoNode>& selectionNode,
			const std::shared_ptr<UndoNode>& previous = nullptr) :
		level(level), selectionNode(selectionNode), previous(previous) {}

	LevelDescriptor level;
	std::shared_ptr<SelectionUndoNode> selectionNode;

	std::shared_ptr<UndoNode> previous;
	std::shared_ptr<UndoNode> next;
};


class EditorScene {
public:
	EditorScene(std::unique_ptr<LevelDescriptor> levelToEdit, const std::function<void()>& syncLevelCallback);

	void update(microseconds dt);
	void toggle(bool transition = true);

	bool copySelection(std::vector<ObstacleDescriptor>* target = nullptr);
	void deleteSelection();
	bool paste(std::vector<ObstacleDescriptor>* source = nullptr);
	bool duplicateSelection();

	void undo();
	void redo();
	void cancelLevelChange();
	void cancelSelectionChange();
	void commitLevelChange();
	void commitSelectionChange();

	bool saveLevel();
	[[nodiscard]] bool isSaved() const { return savedNode == currentNode; }
	void renameLevel(const std::string& newName);
	bool renameLevelFile(const std::string& newName);

	void selectAll();
	void deselectAll();
	[[nodiscard]] bool anythingIsSelected() const;
	[[nodiscard]] SelectionState getSelectionState() const;
	void applySelectionState(const SelectionState& state);

	[[nodiscard]] bool isToggled() const { return toggled; }
	[[nodiscard]] float getTogglePosition() const { return togglePosition.getCurrentPosition(); }
	[[nodiscard]] UndoNode* getCurrentNode() const { return currentNode.get(); }

	std::unique_ptr<LevelDescriptor> level;
	EditorBall ball;
	std::vector<EditorObstacle> obstacles;

	EntityReference selectionFocus = {};
	bool demonstrateMotion = false;

private:
	void syncLevel(); // Uses level as the source of truth
	std::function<void()> syncLevelCallback;
	void syncSelection(); // Uses current node selection state as the source of truth

	bool toggled = false;
	Smoother togglePosition{};

	std::shared_ptr<UndoNode> currentNode;
	std::shared_ptr<UndoNode> savedNode;

	std::vector<ObstacleDescriptor> clipboard;
};


#endif // EDITOR_SCENE_H
