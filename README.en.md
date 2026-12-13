# MNIST-VisNet

A neural network and an inference engine written from scratch, using MNIST handwritten digit recognition as the vehicle, so that every step of "training" and "inference" can be opened up and looked at.

No PyTorch, no TensorFlow, no ONNX Runtime, no inference framework of any kind. Tensors, operators, backpropagation, optimizers, weight files, and the HTTP service are all written by hand.

**中文版: [README.md](README.md)**

---

## What This Project Is

**This is a learning project — not a product, and not a visualization tool.**

There is exactly one reason it exists: to find out what is actually happening inside a neural network. How gradients flow and how weights change during training; how a single pixel turns into the conclusion "this is a 7" during inference. You can *know about* these things from tutorials and papers, but you only *know* them after writing them once yourself.

A word about visualization, since it needs to be clear:

> In this project, visualization is **a means in service of learning, not the goal**.
>
> How far it goes depends on one question: "up to which point does seeing it help me understand?" Where seeing helps, it gets built. Where seeing still doesn't explain the concept, it doesn't. No showy animations, and nothing sacrificed for looks at the cost of correctness.
>
> Put another way: **first an engine that runs and is numerically right, then an engine you can see.** Visualization is one of the conditions that makes learning work here — it is not the KPI of the project.

## Why Not Use an Existing Framework

Three lines of PyTorch will train an MNIST classifier to 99% accuracy. But inside those three lines hide: tensor broadcasting, automatic differentiation, im2col for convolution, the numerical stability of Softmax, weight initialization strategy…

This project opens all of those boxes. So it deliberately takes the "dumb" route: hand-written matrix multiplication, hand-written backpropagation, hand-written weight serialization, hand-written HTTP service.

The price is speed. The payoff is being able to explain where every single number comes from.

## Architecture

```
┌─────────────────────────────────────────────┐
│  Browser (web frontend, Node/Vite)          │
│  canvas drawing → scale & center → 28×28    │
└───────────────────┬─────────────────────────┘
                    │ HTTP  (784 bytes / JSON)
┌───────────────────▼─────────────────────────┐
│  C++ inference service (cpp-httplib)        │
│  service  →  model  →  core (tensor/ops)    │
└───────────────────┬─────────────────────────┘
                    │ reads
              ┌─────▼─────┐
              │ weights   │  ← produced by training CLI
              │  .bin     │
              └─────▲─────┘
                    │ writes
┌───────────────────┴─────────────────────────┐
│  C++ training binary (CLI, standalone exe)  │
│  forward → loss → backward → optimizer step │
└─────────────────────────────────────────────┘
```

Three layers, clean boundaries:

- **Frontend** — owns "how a human inputs". Drawing, preprocessing, displaying the result. No math.
- **Inference service** — owns "one forward pass". Loads weights, computes, returns.
- **Training binary** — owns "where the weights come from". Runs to completion, writes a `.bin` file, exits.

Training and serving are two separate executables, not one. A training crash doesn't take down the service, a protocol change doesn't touch training, and swapping models means swapping a file.

## Tech Choices

| Part | Choice | Reason |
|---|---|---|
| Language | C++20 | `concepts` to constrain operator interfaces, `std::span` for tensor views, designated initializers for weight metadata — all genuinely useful when writing an engine |
| Build | CMake | Cross-platform, emits `compile_commands.json` for the IDE |
| HTTP | cpp-httplib | Single header, zero dependencies, builds on Windows out of the box |
| JSON | nlohmann/json | The de-facto pairing with httplib |
| Frontend | Vite + plain canvas | No framework needed; written by hand is clearer here |
| Dataset | MNIST (IDX format) | Parse the binary yourself — a free lesson in data formats |

Deliberately not used: Eigen (matrix multiplication is hand-written), any inference framework, any frontend UI library.

## Roadmap

| Stage | Content | Acceptance |
|---|---|---|
| 1 | Tensor + fully-connected forward | Matches a reference implementation with same weights/input, error < 1e-6 |
| 2 | Weight serialization & loading | Random weights round-trip save/load identically |
| 3 | Backpropagation + optimizer | Numerical gradient check passes |
| 4 | Train MLP (784-128-10) | Overfits 100 samples to 100%; full test set ≥ 97% |
| 5 | HTTP inference service | `curl` posts 784 bytes, gets 10 probabilities back |
| 6 | Web frontend digit recognition | Handwritten 0–9 all recognized correctly |
| 7 | Convolution / CNN | Test accuracy ≥ 99% |
| 8 | Visualization (as needed) | Per-layer activations, weights, kernels — in service of understanding |

The "overfit 100 samples" check at stage 4 is the important one: if the network can't even memorize 100 images, backpropagation or the optimizer is wrong — don't rush to full-dataset training.

## Design Principles

1. **Training and inference share the same operators.** The same Conv, the same ReLU, must agree bit-for-bit on both sides (padding convention, accumulation order). Otherwise you spend forever chasing "why does the engine differ from training by 0.3".
2. **A layer is an object, not a branch.** Each layer implements a common interface and the network walks them in order. Adding recording or hooks later then requires no change to the math.
3. **The weight file is the only contract.** Training and inference couple through nothing but the `.bin` file. Once the format is fixed, both sides evolve independently.

## Status

**Early planning stage. The core is not implemented yet.**

So far there is only this README. Code starts with the tensor.

## On Reusability

What this project actually produces that outlives it is the middle layer: tensors, operators, a layer abstraction, and a forward runtime. That part is not tied to MNIST and is deliberately decoupled from any specific model.

The scope needs to be stated just as plainly, though: **this repository does one thing — MNIST handwritten digit recognition.** Training, inference, and visualization all revolve around it. The core is written to be general so that it can be reused elsewhere later; that does not mean this repository also implements other models along the way. Other projects get their own repositories.

## License

TBD.