#pragma once

namespace graph_engine {
// 算子基类，无状态
// 所有交互数据在 GraphVertex 中记录
class GraphVertex;
class ClosureContext;
class GraphVertexClosure;
class GraphProcessor {
public:
  GraphProcessor() = default;
  virtual ~GraphProcessor() noexcept;

  // build 阶段调用，processor 可以根据 vertex 的 option
  // 不同，设置不同的运行模式 并记录在 vertex 的 context 上，后续 process
  // 是可以获取
  virtual int32_t setup(GraphVertex &) const noexcept;

  // 节点激活时调用，一般无需实现，目前用于内置算子推导是否需要声明可变依赖
  virtual int32_t on_activate(GraphVertex &) const noexcept;

  // 实际的算子处理函数，分同步和异步版本，process 函数需要确保【可重入】
  virtual int32_t process(GraphVertex &) noexcept;
  virtual void process(GraphVertex &, GraphVertexClosure &&) noexcept;

  virtual void reset(GraphVertex &) noexcept;
};

class GraphFunction : public GraphProcessor {
public:
  // build 阶段调用，传入 GraphVertexBuilder::option 中设置的选项，供定制化
  virtual int32_t setup(const ::std::any *) noexcept;

  // run 阶段调用，执行实际的计算逻辑
  virtual int32_t operator()() noexcept;
  // reset 阶段调用，进行状态重置，以便完成新一轮的 run
  virtual void reset() noexcept;

protected:
  inline GraphVertex &vertex() noexcept;
  inline const GraphVertex &vertex() const noexcept;

private:
virtual int32_t setup(GraphVertex &)const noexcept override final;
};
} // namespace graph_engine