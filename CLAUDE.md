# CLAUDE.md

## プロジェクト概要
- 課題名: philosophers (philo)
- 目的: スレッドとmutexを使った並行プログラミングの基礎を学ぶ
- 現在のフェーズ: 完了（レビュー準備）

## 技術スタック
- 言語: C (C99)
- ビルド: Makefile
- 対象環境: Linux(Ubuntu)

## 制約
docs/architecture/CONSTRAINTS.md を必ず参照。norm・許可関数・メモリ管理等の詳細あり。

## コマンド
- `make`: ビルド
- `make clean`: オブジェクト削除
- `make fclean`: 全削除
- `make re`: リビルド
- `norminette`: norm検査

## ワークフロー
1. 実装前に必ず `/plan` で相談
2. コードは小さな単位で実装・テスト
3. 私の承認なしにコミットしない
4. セッション終了時は `/session-end` でログ出力

## ドキュメント規約
- docs/ 配下は常に最新を維持
- 意思決定は必ず DECISIONS.md に記録
- 学びは LEARNINGS.md に蓄積
- 他人が読む前提で書く

## 参照ドキュメント
- docs/product/subject.pdf - 課題原文
- docs/product/VISION.md - ゴールと背景
- docs/product/BACKLOG.md - タスク優先順位
- docs/product/TEST_CASES.md - テストケース・valgrind使い方
- docs/architecture/CONSTRAINTS.md - 制約詳細
- docs/architecture/ARCHITECTURE.md - 全体設計
- docs/iterations/current/GOAL.md - 今のイテレーション目標

## 現在の状況
- 最終更新: 2025-12-24 00:30
- 進行中タスク: なし（Mandatory完了）
- ブロッカー: なし
- 次のアクション: 提出前最終確認、peer評価準備
