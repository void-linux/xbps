/*-
 * Copyright (c) 2026 Void Linux contributors.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *-
 */
#include <string.h>
#include <atf-c.h>
#include <xbps.h>

ATF_TC(truncated_preamble);
ATF_TC_HEAD(truncated_preamble, tc)
{
	atf_tc_set_md_var(tc, "descr", "Truncated XML preamble inputs are rejected without over-reading");
}

ATF_TC_BODY(truncated_preamble, tc)
{
	static const char *const inputs[] = {
		"<", "<?", "<?xm", "<!", "<!DOCT", "<!--", "<!-- x",
		"", "   ", "not a plist",
	};
	size_t i;

	for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
		xbps_dictionary_t d = xbps_dictionary_internalize(inputs[i]);
		ATF_CHECK_EQ(d, NULL);
	}
}

ATF_TC(valid_plist);
ATF_TC_HEAD(valid_plist, tc)
{
	atf_tc_set_md_var(tc, "descr", "Well-formed plists still internalize");
}

ATF_TC_BODY(valid_plist, tc)
{
	xbps_dictionary_t d;

	d = xbps_dictionary_internalize(
		"<?xml version=\"1.0\"?>\n"
		"<plist version=\"1.0\"><dict>"
		"<key>foo</key><string>bar</string>"
		"</dict></plist>");
	ATF_REQUIRE(d != NULL);
	ATF_CHECK(xbps_string_equals_cstring(
		(xbps_string_t)xbps_dictionary_get(d, "foo"), "bar"));
	xbps_object_release(d);

	d = xbps_dictionary_internalize(
		"<plist><dict><key>k</key><integer>42</integer></dict></plist>");
	ATF_REQUIRE(d != NULL);
	xbps_object_release(d);
}

ATF_TP_ADD_TCS(tp)
{
	ATF_TP_ADD_TC(tp, truncated_preamble);
	ATF_TP_ADD_TC(tp, valid_plist);
	return atf_no_error();
}
