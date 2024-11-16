// Copyright 2022 Chen Jun

#include "armor_tracker/extended_kalman_filter.hpp"

namespace rm_auto_aim
{
ExtendedKalmanFilter::ExtendedKalmanFilter(
  const VecVecFunc & f, const VecVecFunc & h, const VecMatFunc & j_f, const VecMatFunc & j_h,
  const VoidMatFunc & u_q, const VecMatFunc & u_r, const Eigen::MatrixXd & P0,
  const Eigen::VectorXd & z_p, double dt_
  )
: f(f),
  h(h),
  jacobian_f(j_f),
  jacobian_h(j_h),
  update_Q(u_q),
  update_R(u_r),
  P_post(P0),
  n(P0.rows()),
  I(Eigen::MatrixXd::Identity(n, n)),
  x_pri(n),
  x_post(n),
  z_prev(z_p),
  a(4),
  ekf_dt(dt_)
{
}

void ExtendedKalmanFilter::setState(const Eigen::VectorXd & x0) { 
  
  // When EKF Prediction diverges, this is called to reset EKF. 

  // reset the posterior estimation to the observed target_state.
  x_post = x0; 

  // reset previous target_state and acceleration.
  z_prev = x0;
  a = Eigen::VectorXd::Zero(4);
  
  }

Eigen::MatrixXd ExtendedKalmanFilter::predict()
{
  F = jacobian_f(x_post), Q = update_Q();

  // Prediction Step 1: prior x_t+1 = nonlinear tranformation (posterior x_t)
  x_pri = f(x_post);

  // Prediction Step 2: prior P_t+1 状态协方差矩阵的先验预测
  P_pri = F * P_post * F.transpose() + Q;

  // handle the case when there will be no measurement before the next predict: setting default value of x_post and P_post
  x_post = x_pri;
  P_post = P_pri;

  return x_pri;
}

void ExtendedKalmanFilter::update_accel(const Eigen::VectorXd & z)
{
  // Compute acceleration with previous measured target_state and new measured target_state
  Eigen::VectorXd new_a = (z - z_prev) / ekf_dt;
  
  // Update current state as new measured state
  z_prev = z;

  // Update current acceleration
  a = new_a;
}

Eigen::MatrixXd ExtendedKalmanFilter::update(const Eigen::VectorXd & z)
{

  // Prepare for update: Compute jacobian H and 观测噪声协方差矩阵 R
  H = jacobian_h(x_pri), R = update_R(z);

  // Update Step 1: Kalman Gain update
  K = P_pri * H.transpose() * (H * P_pri * H.transpose() + R).inverse();

  // Update Step 2: Update xt+1 from prior to posterior, using Kalman Gain, Jacobian and new measured target_state.
  // Update the first 9 entries; not including acceleration
  x_post = x_pri + K * (z - h(x_pri));
  // Update the last 4 entries, which is acceleration, by directly assigning the computed value
  update_accel(z);
  x_post.tail(4) = a;

  // Update Step 3: update Pt+1 from prior to posterior, using Kalman Gain, Jacobian and new measuredd target_state.
  P_post = (I - K * H) * P_pri;

  return x_post;
}

}  // namespace rm_auto_aim
