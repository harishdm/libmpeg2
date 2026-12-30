/******************************************************************************
 *
 * Copyright (C) 2026 Ittiam Systems Pvt Ltd, Bangalore
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 ******************************************************************************/

#include <gtest/gtest.h>

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "DecHelper.h"
#include "TestEnums.h"

namespace libmpeg2 {
namespace test {

struct DecodeStreamConfig {
  std::string inputFile;
  Format format;
  std::string refMd5File;
};

void PrintTo(const DecodeStreamConfig& config, ::std::ostream* os) {
  *os << config.inputFile;
}

// Helper to resolve absolute file path for test assets
static std::string getFullPath(const std::string& inputFile) {
  if (const char* envPath = std::getenv("MPEG2_TEST_DIR")) {
    if (envPath[0] != '\0') {
      return std::string(envPath) + "/" + inputFile;
    }
  }
  return inputFile;
}

class DecTestFixture
    : public ::testing::TestWithParam<std::tuple<DecodeStreamConfig, size_t>> {
 protected:
  DecTestFixture() = default;
  ~DecTestFixture() override = default;
};

TEST_P(DecTestFixture, DecodeVerify) {
  auto [config, cores] = GetParam();

  std::string inputPath = getFullPath(config.inputFile);
  std::string refMd5Path = getFullPath(config.refMd5File);

  auto builder = DecHelper::Builder()
                     .setInputFilePath(inputPath)
                     .setRefMd5Path(refMd5Path)
                     .setFormat(config.format)
                     .setCores(cores);

  std::unique_ptr<DecHelper> helper = builder.build();
  ASSERT_NE(helper, nullptr)
      << "Failed to build DecHelper for input: " << inputPath;
  EXPECT_TRUE(helper->decodeFile())
      << "Decoding failed for input: " << inputPath;
  EXPECT_GT(helper->numRefMd5s(), 0u)
      << "Expected reference MD5s for input: " << inputPath;
  EXPECT_EQ(helper->numFramesDecoded(), helper->numRefMd5s())
      << "Decoded frame count mismatch for input: " << inputPath;
}

static const std::vector<DecodeStreamConfig> kDecodeStreams = {
    {"MEI/MEI.stream16v2", Format::yuv420p, "MEI/MEI_md5.txt"},
    {"MEI.stream16/MEI.stream16.long", Format::yuv420p, "MEI.stream16/MEI.stream16_md5.txt"},
    {"TI_c1_2/TI_c1_2.bits", Format::yuv420p, "TI_c1_2/TI_c1_2_md5.txt"},
    {"Tek-5-long_conf4/conf4.bit", Format::yuv420p, "Tek-5-long_conf4/conf4_md5.txt"},
    {"Tek-5.2_conf4/conf4.bit", Format::yuv420p, "Tek-5.2_conf4/conf4_md5.txt"},
    {"att/att.bits", Format::yuv420p, "att/att_md5.txt"},
    {"bits_conf_lep_11/bits_conf_lep_11.bits", Format::yuv420p, "bits_conf_lep_11/bits_conf_lep_11_md5.txt"},
    {"ccm1/ccm1.mpg", Format::yuv420p, "ccm1/ccm1_md5.txt"},
    {"conf2/conf2.bits", Format::yuv420p, "conf2/conf2_md5.txt"},
    {"gi6_bit_stream/bit_stream", Format::yuv420p, "gi6_bit_stream/bit_stream_md5.txt"},
    {"gi7_bit_stream/bit_stream", Format::yuv420p, "gi7_bit_stream/bit_stream_md5.txt"},
    {"gi_9_bit_stream/bit_stream", Format::yuv420p, "gi_9_bit_stream/bit_stream_md5.txt"},
    {"gi_stream/gi_stream", Format::yuv420p, "gi_stream/gi_stream_md5.txt"},
    {"hhi_burst_long/hhi_burst_long.bits", Format::yuv420p, "hhi_burst_long/hhi_burst_long_md5.txt"},
    {"hhi_burst_short/hhi_burst_short.bits", Format::yuv420p, "hhi_burst_short/hhi_burst_short_md5.txt"},
    {"ibm-bw/ibm-bw.BITS", Format::yuv420p, "ibm-bw/ibm-bw_md5.txt"},
    {"mcp10ccett/mcp10ccett.bits", Format::yuv420p, "mcp10ccett/mcp10ccett_md5.txt"},
    {"mei_2stream/mei_2stream.4f", Format::yuv420p, "mei_2stream/mei_2stream_md5.txt"},
    {"mei_2stream.60f/mei_2stream.60f.new", Format::yuv420p, "mei_2stream.60f/mei_2stream.60f_md5.txt"},
    {"nokia6_dual/nokia6_dual.bit", Format::yuv420p, "nokia6_dual/nokia6_dual_md5.txt"},
    {"nokia6_dual_60/nokia6_dual_60.bit", Format::yuv420p, "nokia6_dual_60/nokia6_dual_60_md5.txt"},
    {"nokia7_dual/nokia7_dual.bit", Format::yuv420p, "nokia7_dual/nokia7_dual_md5.txt"},
    {"ntr_skipped_v3/ntr_skipped_v3.bits", Format::yuv420p, "ntr_skipped_v3/ntr_skipped_v3_md5.txt"},
    {"sony-ct1/sony-ct1.bits", Format::yuv420p, "sony-ct1/sony-ct1_md5.txt"},
    {"sony-ct2/sony-ct2.bits", Format::yuv420p, "sony-ct2/sony-ct2_md5.txt"},
    {"sony-ct3/sony-ct3.bs", Format::yuv420p, "sony-ct3/sony-ct3_md5.txt"},
    {"sony-ct4/sony-ct4.bs", Format::yuv420p, "sony-ct4/sony-ct4_md5.txt"},
    {"tcela-6/tcela-6.bits", Format::yuv420p, "tcela-6/tcela-6_md5.txt"},
    {"tcela-7/tcela-7.bits", Format::yuv420p, "tcela-7/tcela-7_md5.txt"},
    {"tcela-8/tcela-8.bits", Format::yuv420p, "tcela-8/tcela-8_md5.txt"},
    {"tcela-9/tcela-9.bits", Format::yuv420p, "tcela-9/tcela-9_md5.txt"},
    {"tcela-10/tcela-10.bits", Format::yuv420p, "tcela-10/tcela-10_md5.txt"},
    {"tcela-14/tcela-14.bits", Format::yuv420p, "tcela-14/tcela-14_md5.txt"},
    {"tcela-14.short/tcela-14.short.bits", Format::yuv420p, "tcela-14.short/tcela-14.short_md5.txt"},
    {"tcela-15/tcela-15.bits", Format::yuv420p, "tcela-15/tcela-15_md5.txt"},
    {"tcela-16/tcela-16.bits", Format::yuv420p, "tcela-16/tcela-16_md5.txt"},
    {"tcela-17/tcela-17.bits", Format::yuv420p, "tcela-17/tcela-17_md5.txt"},
    {"tcela-18/tcela-18.bits", Format::yuv420p, "tcela-18/tcela-18_md5.txt"},
    {"tcela-19/tcela-19.bits", Format::yuv420p, "tcela-19/tcela-19_md5.txt"},
    {"teracom_vlc4/teracom_vlc4.bin", Format::yuv420p, "teracom_vlc4/teracom_vlc4_md5.txt"},
    {"test/test.mpg", Format::yuv420p, "test/test_md5.txt"},
    {"toshiba_DPall-0/toshiba_DPall-0.mpg", Format::yuv420p, "toshiba_DPall-0/toshiba_DPall-0_md5.txt"},
    {"video/video.bits", Format::yuv420p, "video/video_md5.txt"},
};

INSTANTIATE_TEST_SUITE_P(DecoderRegression, DecTestFixture,
                         ::testing::Combine(::testing::ValuesIn(kDecodeStreams),
                                            ::testing::Values(1, 2, 3, 4)));

}  // namespace test
}  // namespace libmpeg2
