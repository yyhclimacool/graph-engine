#pragma once

#include <cstdint>
#include <functional>

namespace graph_engine {
// 图执行器，采用相应调度机制来执行一个图节点
class Closure;
class GraphVertex;
class GraphVertexClosure;
class ClosureContext;

class GraphExecutor {
  GraphExecutor() = default;
  virtual ~GraphExecutor() noexcept {};
  // 创建一个适应相应调度机制的 closure
  virtual Closure create_closure() noexcept = 0;
  // 使用相应的调度机制执行一个 vertex
  // 通过 GraphVertexClosure 的生命周期来表达执行结束
  // 返回非 0 标识未能完成调度，此时确保 vertex 未被执行，且 closure 依旧可用
  // 注：不在此处进行 fail 标记，避免死锁
  virtual int32_t run(GraphVertex *vertex,
                      GraphVertexClosure &&closure) noexcept = 0;
  // 使用相应的调度机制执行一个 closure 的 callback
  // 返回非 0 标识未能完成调度，此时确保 callback 未被执行
  virtual int32_t run(ClosureContext *closure,
                      std::function<void(Closure &&)> *callback) noexcept = 0;
};

// 使用 bthread 进行调度的图执行器
class BthreadGraphExecutor : public GraphExecutor {
public:
  static BthreadGraphExecutor &instance() noexcept {
    static BthreadGraphExecutor executor;
    return executor;
  }
  virtual Closure create_closure() noexcept override;
  virtual int32_t run(GraphVertex *vertex,
                      GraphVertexClosure &&closure) noexcept override;
  virtual int32_t
  run(ClosureContext *closure,
      std::function<void(Closure &&)> *callback) noexcept override;
};
} // namespace graph_engine