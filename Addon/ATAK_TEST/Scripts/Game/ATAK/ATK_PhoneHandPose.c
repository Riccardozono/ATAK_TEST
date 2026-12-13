// Applies temporary local offsets to the character's own left arm.
class ATK_PhoneHandPose
{
 protected ChimeraCharacter m_Character;
 protected TNodeId m_UpperBone;
 protected TNodeId m_ElbowBone;
 protected TNodeId m_WristBone;
 protected vector m_UpperOffset[4];
 protected vector m_ElbowOffset[4];
 protected bool m_Applied;

 void ATK_PhoneHandPose(ChimeraCharacter character)
 {
  m_Character = character;
  Animation animation = character.GetAnimation();
  if (animation)
  {
   m_UpperBone = animation.GetBoneIndex("LeftArm");
   m_ElbowBone = animation.GetBoneIndex("LeftForeArm");
   m_WristBone = animation.GetBoneIndex("LeftHand");
  }
  Math3D.MatrixIdentity4(m_UpperOffset);
  Math3D.MatrixIdentity4(m_ElbowOffset);
 }

 ChimeraCharacter GetCharacter() { return m_Character; }

 bool Update(vector gripWorld, float weight)
 {
  vector upper[4], elbow[4], wrist[4];
  Animation animation = m_Character.GetAnimation();
  if (!animation || !animation.GetBoneMatrix(m_UpperBone, upper) || !animation.GetBoneMatrix(m_ElbowBone, elbow) || !animation.GetBoneMatrix(m_WristBone, wrist))
   return false;

  // Recover the animated pose by removing our offsets from the sampled bones.
  vector elbowLocal[4], wristLocal[4], inverse[4];
  Math3D.MatrixInvMultiply4(upper, elbow, elbowLocal);
  Math3D.MatrixInvMultiply4(elbow, wrist, wristLocal);
  Math3D.MatrixGetInverse4(m_UpperOffset, inverse);
  Math3D.MatrixMultiply4(upper, inverse, upper);
  Math3D.MatrixGetInverse4(m_ElbowOffset, inverse);
  Math3D.MatrixMultiply4(elbowLocal, inverse, elbowLocal);
  Math3D.MatrixMultiply4(upper, elbowLocal, elbow);
  Math3D.MatrixMultiply4(elbow, wristLocal, wrist);

  vector upperArm = elbow[3] - upper[3];
  vector forearm = wrist[3] - elbow[3];
  vector requested = vector.Lerp(wrist[3], m_Character.CoordToLocal(gripWorld), weight);
  vector reach = requested - upper[3];
  float upperLength = upperArm.Length();
  float foreLength = forearm.Length();
  if (reach.LengthSq() < 0.000001 || upperLength < 0.01 || foreLength < 0.01)
   return false;

  // Keep arm lengths fixed and bend the elbow on the outside of the chest.
  vector axis = reach.Normalized();
  float distance = Math.Clamp(reach.Length(), Math.AbsFloat(upperLength - foreLength) + 0.002, upperLength + foreLength - 0.002);
  vector bend = upperArm - axis * vector.Dot(upperArm, axis);
  vector outward = "-1 -0.6 0";
  outward = outward - axis * vector.Dot(outward, axis);
  bend = vector.Lerp(bend.Normalized(), outward.Normalized(), weight * 0.65);
  if (bend.LengthSq() < 0.000001)
   return false;

  float axisLength = (upperLength * upperLength + distance * distance - foreLength * foreLength) / (2.0 * distance);
  float elbowLift = Math.Sqrt(Math.Max(0, upperLength * upperLength - axisLength * axisLength));
  vector desiredElbow = upper[3] + axis * axisLength + bend.Normalized() * elbowLift;
  vector desiredWrist = upper[3] + axis * distance;

  vector upperPose[4], elbowBase[4], elbowPose[4], wristBase[4];
  TurnBone(upper, upperArm, desiredElbow - upper[3], upperPose);
  Math3D.MatrixMultiply4(upperPose, elbowLocal, elbowBase);
  Math3D.MatrixMultiply4(elbowBase, wristLocal, wristBase);
  TurnBone(elbowBase, wristBase[3] - elbowBase[3], desiredWrist - elbowBase[3], elbowPose);
  Math3D.MatrixInvMultiply4(upper, upperPose, m_UpperOffset);
  Math3D.MatrixInvMultiply4(elbowBase, elbowPose, m_ElbowOffset);
  m_UpperOffset[3] = vector.Zero;
  m_ElbowOffset[3] = vector.Zero;

  m_Applied = true;
  if (!animation.SetBoneMatrix(m_Character, m_UpperBone, m_UpperOffset) || !animation.SetBoneMatrix(m_Character, m_ElbowBone, m_ElbowOffset))
  {
   Reset();
   return false;
  }
  return true;
 }

 void Reset()
 {
  if (!m_Applied)
   return;
  m_Applied = false;
  if (!m_Character || m_Character.IsDeleted())
   return;
  Animation animation = m_Character.GetAnimation();
  if (!animation)
   return;
  Math3D.MatrixIdentity4(m_UpperOffset);
  Math3D.MatrixIdentity4(m_ElbowOffset);
  animation.SetBoneMatrix(m_Character, m_UpperBone, m_UpperOffset);
  animation.SetBoneMatrix(m_Character, m_ElbowBone, m_ElbowOffset);
 }


 protected static vector Cross(vector a, vector b)
 {
  return Vector(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
 }

 // Rotate only the bone axes, leaving the joint at its original location.
 protected static void TurnBone(vector base[4], vector from, vector to, out vector pose[4])
 {
  from = from.Normalized();
  to = to.Normalized();
  vector spin = Cross(from, to);
  float cosine = Math.Clamp(vector.Dot(from, to), -1.0, 1.0);
  if (cosine < -0.9999)
  {
   vector perpendicular = Cross(from, vector.Up);
   if (perpendicular.LengthSq() < 0.001)
    perpendicular = Cross(from, "1 0 0");
   perpendicular = perpendicular.Normalized();
   for (int i = 0; i < 3; i++)
    pose[i] = perpendicular * (2 * vector.Dot(perpendicular, base[i])) - base[i];
  }
  else
  {
   for (int i = 0; i < 3; i++)
   {
    vector turn = Cross(spin, base[i]);
    pose[i] = base[i] + turn + Cross(spin, turn) / (1.0 + cosine);
   }
  }
  pose[3] = base[3];
 }
}

