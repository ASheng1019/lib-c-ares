/* SPDX-License-Identifier: BSD-3-Clause */

/* Copyright (c) 2026, Sheng. */

#include <ares.h>
#include <netdb.h>
#include <string.h>
#include <uk/test.h>

UK_TESTCASE(cares, channel_configuration)
{
	struct ares_options options = {0};
	ares_channel_t *channel = NULL;
	char *servers;
	int ret;

	ret = ares_library_init(ARES_LIB_INIT_ALL);
	UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
	if (ret != ARES_SUCCESS)
		return;
	ret = ares_init_options(&channel, &options, 0);
	UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
	if (ret == ARES_SUCCESS) {
		ret = ares_set_servers_ports_csv(channel, "192.0.2.53:5353");
		UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
		servers = ares_get_servers_csv(channel);
		UK_TEST_EXPECT(servers && !strcmp(servers, "192.0.2.53:5353"));
		ares_free_string(servers);
		ares_destroy(channel);
	}
	ares_library_cleanup();
}

UK_TESTCASE(cares, poll_event_thread)
{
	struct ares_options options = { .evsys = ARES_EVSYS_POLL };
	ares_channel_t *channel = NULL;
	int ret;
	int i;

	ret = ares_library_init(ARES_LIB_INIT_ALL);
	UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
	if (ret != ARES_SUCCESS)
		return;
	UK_TEST_EXPECT(ares_threadsafety());
	for (i = 0; i < 3; i++) {
		ret = ares_init_options(&channel, &options,
					ARES_OPT_EVENT_THREAD);
		UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
		if (ret != ARES_SUCCESS)
			break;
		ares_destroy(channel);
		channel = NULL;
	}
	ares_library_cleanup();
}

UK_TESTCASE(cares, parse_a_reply)
{
	/* One A answer for example.test, with a compressed answer name. */
	static const unsigned char reply[] = {
		0x12, 0x34, 0x81, 0x80, 0, 1, 0, 1, 0, 0, 0, 0,
		7, 'e', 'x', 'a', 'm', 'p', 'l', 'e',
		4, 't', 'e', 's', 't', 0, 0, 1, 0, 1,
		0xc0, 0x0c, 0, 1, 0, 1, 0, 0, 0, 60, 0, 4,
		192, 0, 2, 42
	};
	static const unsigned char expected[] = {192, 0, 2, 42};
	struct hostent *host = NULL;
	int ret;

	ret = ares_library_init(ARES_LIB_INIT_ALL);
	UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
	if (ret != ARES_SUCCESS)
		return;
	ret = ares_parse_a_reply(reply, sizeof(reply), &host, NULL, NULL);
	UK_TEST_EXPECT_SNUM_EQ(ret, ARES_SUCCESS);
	UK_TEST_EXPECT(host && host->h_length == 4 && host->h_addr_list &&
		       host->h_addr_list[0]);
	if (host && host->h_length == 4 && host->h_addr_list &&
	    host->h_addr_list[0]) {
		UK_TEST_EXPECT(!strcmp(host->h_name, "example.test"));
		UK_TEST_EXPECT(!memcmp(host->h_addr_list[0], expected,
				       sizeof(expected)));
	}
	if (host)
		ares_free_hostent(host);
	host = NULL;
	ret = ares_parse_a_reply(reply, sizeof(reply) - 1, &host, NULL, NULL);
	UK_TEST_EXPECT(ret != ARES_SUCCESS);
	UK_TEST_EXPECT(!host);
	if (host)
		ares_free_hostent(host);
	ares_library_cleanup();
}

uk_testsuite_register(cares, NULL);
