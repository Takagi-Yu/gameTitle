#include "Enemy.h"
#include "Player.h"

void Enemy::Initialize(Model* model, Camera* camera, const Vector3& position) {

	assert(model);

	model_ = model;

	camera_ = camera;

	worldTransform_.Initialize();
	worldTransform_.translation_ = position;


	speed_ = {0.02f, 0.06f};

}

void Enemy::Update() {
	if (speed_.x > 0.0f) {
		worldTransform_.translation_.x += speed_.x;
		if (worldTransform_.translation_.x >= 22.0f) {
			speed_.x = speed_.x * -1.0f;
		}
	}

	if (speed_.x < 0.0f) {
		worldTransform_.translation_.x += speed_.x;
		if (worldTransform_.translation_.x <= 12.0f) {
			speed_.x = speed_.x * -1.0f;
		}
	}

	WorldTransformUpdate(worldTransform_);
}

void Enemy::Draw() {
	model_->Draw(worldTransform_, *camera_);

}

Vector3 Enemy::GetWorldPosition() const {

	Vector3 worldPos;
	// ワールド行列の平行移動成分を取得（ワールド座標）
	worldPos.x = worldTransform_.translation_.x;
	worldPos.y = worldTransform_.translation_.y;
	worldPos.z = worldTransform_.translation_.z;
	return worldPos;
}
AABB Enemy::GetAABB() {

	Vector3 worldPos = GetWorldPosition();

	AABB aabb;

	aabb.min = {worldPos.x - kEnemyWidth / 2.0f, worldPos.y - kEnemyHeight / 2.0f, worldPos.z - kEnemyWidth / 2.0f};
	aabb.max = {worldPos.x + kEnemyWidth / 2.0f, worldPos.y + kEnemyHeight / 2.0f, worldPos.z + kEnemyWidth / 2.0f};

	return aabb;
}

