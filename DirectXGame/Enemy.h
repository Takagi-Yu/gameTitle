#pragma once
#include "KamataEngine.h"
#include "Math.h"

using namespace KamataEngine;

class MapChipField;
class Player;

class Enemy {
public:
	void Initialize(Model* model, Camera* camera, const Vector3& position);
	void Update();
	void Draw();

	// ワールド座標を取得
	Vector3 GetWorldPosition() const;

	AABB GetAABB();

	// 02_07 スライド4枚目
	void SetMapChipField(MapChipField* mapChipField) { mapChipField_ = mapChipField; }

private:
	WorldTransform worldTransform_;
	Model* model_ = nullptr;
	Camera* camera_ = nullptr;

	Vector2 speed_ = {};

	// 02_07 マップチップによるフィールド
	MapChipField* mapChipField_ = nullptr;

	// 当たり判定サイズ
	static inline const float kEnemyWidth = 3.0f;
	static inline const float kEnemyHeight = 3.0f;

	static inline const float kBulletWidth = 0.4f;
	static inline const float kBulletHeight = 0.4f;
};
