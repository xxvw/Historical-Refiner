# historical-refiner

`historical-refiner` は、為替のOHLCV CSVにテクニカル指標を追記するためのC++20製バッチツールです。

Pythonなどで機械学習を行う前に、移動平均線やRSIなどの特徴量を事前計算しておくことを目的にしています。

入力CSVは1行ずつストリーミング処理するため、CSV全体をメモリに保持しません。各インジケーターは、自分に必要なローリング状態だけを保持します。

## 入力形式

最初のバージョンでは、以下のヘッダーと昇順ソート済みのタイムスタンプを前提にしています。

```csv
timestamp,open,high,low,close,volume
2024-01-01 00:00:00,141.23,141.30,141.10,141.20,12345
```

## デフォルト指標

- SMA: 5, 10, 20, 50, 100, 200
- EMA: 5, 10, 20, 50, 100, 200
- RSI: 7, 14, 21
- Bollinger Bands: 20期間, 2.0シグマ
- ATR: 7, 14, 21
- MACD: 12, 26, 9
- Stochastic: 14, 3
- ROC: 10, 20
- Momentum: 10, 20

計算に必要な期間が足りないウォームアップ行は、空のCSVフィールドとして出力します。

## ビルド

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Releaseビルドでは `-O3` を使います。コンパイラが対応している場合は、`-march=native` のようなネイティブCPU向け最適化も有効になります。

## 実行

```bash
./build/historical-refiner --input data/usdjpy.csv --output out/usdjpy_features.csv
```

バックエンドは `auto`、`cpu`、`gpu` から選択できます。

```bash
./build/historical-refiner --input data/usdjpy.csv --output out/usdjpy_features.csv --backend auto
./build/historical-refiner --input data/usdjpy.csv --output out/usdjpy_features.csv --backend cpu
./build/historical-refiner --input data/usdjpy.csv --output out/usdjpy_features.csv --backend gpu
```

`auto` は、対応GPUバックエンドが利用できる場合にGPUを選択し、利用できない場合はCPUへフォールバックします。macOSではMetalを使ってGPUの利用可否を検出します。

現在の指標計算は行ごとの依存が多いため、正しさの基準となる実処理はCPUストリーミングです。GPUはバックエンド選択と可用性検出の基盤を用意しており、将来的なチャンク単位の高速化に拡張できます。

## 複数ファイル処理

`--input` と `--output` のペアを複数指定すると、複数CSVを並列処理できます。

```bash
./build/historical-refiner \
  --input data/usdjpy.csv --output out/usdjpy_features.csv \
  --input data/eurusd.csv --output out/eurusd_features.csv \
  --jobs 2
```

## テスト

```bash
ctest --test-dir build --output-on-failure
```

## パフォーマンス方針

- CSVをストリーミング処理し、メモリ使用量を指標のルックバック期間に依存させます。
- ローリング指標は固定長リングバッファを使います。
- CSV入力と出力には大きめのファイルバッファを使います。
- 数値パースは `std::from_chars` を優先し、利用できない場合は `strtod` にフォールバックします。
- GPUはバックエンド検出と選択に対応し、非対応環境ではCPUへフォールバックします。

## ライセンス

MIT Licenseです。詳細は [LICENSE](LICENSE) を参照してください。
