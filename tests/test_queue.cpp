#include <gtest/gtest.h>
#include <queue>
#include <string>

TEST(QueueRoundTrip, BasicOperations) {
  std::queue<std::string> q;
  q.push("alpha");
  q.push("beta");
  ASSERT_EQ(q.front(), "alpha");
  q.pop();
  ASSERT_EQ(q.front(), "beta");
  q.pop();
  ASSERT_TRUE(q.empty());
}
